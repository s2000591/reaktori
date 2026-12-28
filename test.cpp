#include "Engine.h"
#include <cassert>
// Render noise-free controls and compare changed layers independently.
double difference(int type,int place,double foundation,double character,bool silenceBody) {
    Engine a,b;
    for(auto* e:{&a,&b}) {
        e->prepare(48000);
        e->target.fill(0);
        e->target[0]=type/8.;
        e->target[1]=place/6.;
        e->target[2]=silenceBody?0.:.7;
        e->p=e->target;
        e->on(57,.75);
    }
    b.p[10]=b.target[10]=foundation;
    b.p[11]=b.target[11]=character;
    double sum=0;
    for(int i=0;i<48000;++i) {
        const double diff=a.tick()[0]-b.tick()[0];
        sum+=diff*diff;
    }
    return std::sqrt(sum/48000);
}

int main() {
    for(int type=0;type<9;++type) {
        assert(difference(type,1,1,0,true)>.02);
        assert(difference(type,1,0,1,false)>.01);
    }
    assert(difference(3,1,0,1,true)==0);
    assert(difference(3,3,0,1,true)>.001);
    for(double fs : {44100.,48000.,96000.}) {
        Engine e;
        e.prepare(fs);
        for(int i=0;i<500;i++) assert(e.tick()[0]==0);
        for(int i=0;i<32;i++) e.on(30+i,1);
        e.target.fill(1);
        e.target[9]=0; // keep the environment audible during automation
        for(int i=0;i<fs;i++) {
            if(i%3000==0) {
                e.target[0]=(i/3000%9)/8.;
                e.target[1]=(i/3000%7)/6.;
            }
            for(float x:e.tick()) assert(std::isfinite(x) && std::abs(x)<.89);
        }
        e.off();
        e.target[4]=0;
        for(int i=0;i<fs*8;i++) e.tick();
        for(float x:e.tick()) assert(std::abs(x)<.0001);
    }
}
