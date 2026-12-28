#pragma once
#include "Character.h"
struct Scene {
    static constexpr int legacyCount=10, count=12;
    inline static constexpr const char* names[]={"Type","Place","Power","Coolant","Afterglow",
        "Machinery","Clicks","Blue glow","Instability","Spent fuel","Foundation","Character"};
    inline static constexpr std::array<double,count> defaults={0,1./6,.68,.45,.6,.54,.27,.54,.38,0,.54,.73};
    // Sound design coefficients, independent of physical reactor data.
    struct Colour {double iron,foam,beat,air,metal,choir;};
    static constexpr Colour colours[]={
        {.82,.08,.18,.13,.09,.28},{.45,1,.25,.23,.12,.19},{1,.14,.96,.08,.38,.07},
        {.49,.32,.6,.21,.56,.47},{.28,.03,.26,1,.19,.52},{.8,.18,.33,.15,.93,.13},
        {.64,.62,.08,.09,.17,.57},{.18,.54,.05,.22,.46,.99},{.31,.02,.4,.76,.68,1}};
    struct Position {double filter,room,motor,glow;};
    static constexpr Position places[]={{.13,.14,.32,.4},{.6,.89,.73,.68},{.73,.54,1.8,.18},
        {.19,1.25,.78,.2},{.029,.72,.44,.34},{.87,.4,.18,1.7},{.066,.26,.25,.56}};
    Colour c{};
    Position loc{};
    Space walls;
    Character layer;
    double sampleRate=48000;
    double vent=0,liquid=0,click=0,drop=0,bubble=0,spin=0,hum=0,breath=0,lf=0,rf=0;
    void step(double t,double fs,const auto& p,double n) {
        sampleRate=fs;
        layer.step(t,fs,int(std::round(8*p[0])),int(std::round(6*p[1])),n,drop);
        auto approach=[&](double& x,double y){x+=(y-x)*5/fs;};
        auto q=colours[int(std::round(8*p[0]))];
        approach(c.iron,q.iron); approach(c.foam,q.foam); approach(c.beat,q.beat);
        approach(c.air,q.air); approach(c.metal,q.metal); approach(c.choir,q.choir);
        auto h=places[int(std::round(6*p[1]))];
        approach(loc.filter,h.filter); approach(loc.room,h.room);
        approach(loc.motor,h.motor); approach(loc.glow,h.glow);
        breath=.51+.29*std::sin(.37*t)+.18*std::sin(.72*t+.4);
        vent+=(n-vent)*3200/fs;
        liquid+=(vent-liquid)*380/fs;
        if(n>1-(2+32*breath)/fs) click=1;
        click-=click*840/fs;
        if(n< -1+(5+42*breath)/fs) drop=1;
        drop-=drop*31/fs;
        bubble+=tau*(290+470*(1-drop)+80*breath)/fs;
        spin+=tau*(1.9+c.beat+breath*.12)/fs;
    }
    void voice(const auto& v,const auto& p,double t,double,double& l,double& r) {
        double a=v.phase,b=v.companion;
        double swell=.5+.5*std::sin(.46*t+6*v.drift);
        double fm=p[8]*c.metal*(1.2+breath)*std::sin(3*b);
        double body=.56*std::sin(a+fm)+.27*std::sin(b)+.19*std::sin(2*a+.3);
        double x=p[2]*(.3+c.iron)*std::tanh(body*(1+c.iron))*(1-.38*c.beat*std::cos(spin));
        double blue=p[7]*loc.glow*c.choir*(.3+swell)*(.36*std::sin(2*b)+
                    .19*std::sin(3*a+.52*std::sin(b))+.13*std::sin(5*b));
        double edge=c.metal*.14*std::sin(a*4+fm)+c.air*.11*std::sin(b*3+.4*vent);
        if(p[11]>0) {
            const double amount=.72*p[11]*std::clamp(2.-38*v.freq/sampleRate,0.,1.);
            x+=amount*(p[2]*layer.voice(v,t,p[8])-.67*x);
        }
        double level=v.amp*(1-p[9]*(1-v.released));
        l+=level*((x+p[2]*edge)*(1-v.pan)+blue*(1+v.pan));
        r+=level*((x+p[2]*edge)*(1+v.pan)+blue*(1-v.pan));
    }
    void environment(const auto& p,double fs,double,double bass,double n,double m,
                     double& l,double& r,double env) {
        hum+=tau*bass*(1+.012*breath)/fs;
        double pump=p[5]*loc.motor*(.26+.54*c.beat)*(.7+.3*std::cos(3*spin))*
            (std::sin(hum)+.41*std::sin(3*hum)+.19*std::sin(7*hum));
        double water=p[3]*(c.foam*(.37*drop*std::sin(bubble)+1.4*liquid)+c.air*.68*vent);
        double k=p[6]*click;
        double gain=env*(1-p[9]);
        l+=gain*(pump+water*(1+.43*std::sin(spin*.13))+k*n);
        r+=gain*(pump+water*(1-.43*std::sin(spin*.13))+k*m);
        layer.room(l,r,fs,p[10],p[11],gain);
    }
    void space(double& l,double& r,double fs,const auto&) {
        lf+=loc.filter*(l-lf); rf+=loc.filter*(r-rf);
        l=lf;r=rf;
        walls.run(l,r,fs,loc.room,.32,.78);
    }
};
