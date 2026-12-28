#pragma once
#include "Space.h"

// A parallel bank keeps the original interferometers running through every change.
struct Character {
    std::array<double,9> mix{};
    double slab=0, grid=0, rotor=0, tunnel=0, wallL=0, wallR=0;
    double airLow=0, airHigh=0, pulse=0, crest=0, arc=0, mist=0;
    void step(double t,double fs,int type,int place,double n,double drop) {
        mist+=(drop-mist)*180/fs;
        constexpr double motors[]={35.7,41.2,32.1,37.4,44.7,39.6,33.2,46.6,42.4};
        double speed=36;
        for(int i=0;i<9;++i) {
            mix[i]+=5/fs*((i==type)-mix[i]);
            if(i!=type && mix[i]<1e-7) mix[i]=0;
            speed+=mix[i]*(motors[i]-36);
        }
        tunnel+=5/fs*((place==3)-tunnel);
        slab+=tau*(speed+.13*std::sin(.22*t))/fs;
        rotor+=tau*(speed+.24+.21*std::sin(.48*t))/fs;
        grid+=tau*50/fs;
        airLow+=(n-airLow)*900/fs;
        airHigh+=(n-airHigh)*4700/fs;
        pulse=std::sin(.27*t);
        crest=.5+.5*std::cos(.47*t+.9*std::sin(.27*t));
        arc=std::sin(1.34*t+2.7*std::sin(.56*t));
    }

    // 'half' and 'alloy' are free phases. Dividing a wrapped oscillator phase
    // directly would introduce a jump at each cycle.
    double voice(const auto& v,double t,double instability) const {
        const double a=v.phase, b=v.companion;
        const double cycle=t*(.63+.19*v.drift)+5*v.pan;
        double y=0;
        if(mix[0]) { // PWR: two slowly beating pressure waves
            y+=mix[0]*(.63*std::sin(v.half)+.51*std::sin(v.half+.95*std::sin(cycle))
                       +.28*std::sin(a+.39*pulse));
        }
        if(mix[1]) { // BWR: sprays of harmonics sweep upward with the bubble envelope
            const double lower=.5+.5*std::sin(cycle*3);
            y+=mix[1]*(.47*std::sin(b)+(lower+.32)*(.35*std::sin(2*b)+
                .54*mist*std::sin(4*a-6*mist)+.29*std::sin(3*b-3*mist)));
        }
        if(mix[2]) { // RBMK: independent uneven shutters
            const double gate=.62+.25*std::sin(8.7*cycle)+.13*std::sin(13.9*cycle);
            y+=mix[2]*gate*(1.16*std::sin(v.half)+.57*std::sin(3*v.half+.4*pulse)
                           +.24*std::sin(5*v.half));
        }
        if(mix[3]) { // CANDU: exchange energy between a pair of detuned pipes
            const double flow=.5+.49*std::sin(cycle+1.3*pulse);
            y+=mix[3]*(.41*std::sin(a)+.72*(flow*std::sin(3*a+.47*std::sin(2*b))
                         +(1-flow)*std::sin(3*b+.47*std::sin(2*a)))+.24*std::sin(5*b));
        }
        if(mix[4]) { // AGR: noise in two shifting vowel bands
            const double gust=2.7*(airHigh-airLow);
            y+=mix[4]*(.48*std::sin(b)+(.52+.28*pulse)*std::sin(2*b+gust)
                +(.34-.26*pulse)*std::sin(4*b+1.5*gust));
        }
        if(mix[5]) // Sodium: inharmonic PM at a fixed ratio
            y+=mix[5]*(.72*std::sin(a+(.37+instability*(1.8+crest))*std::sin(v.alloy))
                       +.32*std::sin(2*b+.5*std::sin(v.alloy)));
        if(mix[6]) { // Salt: very slow odd harmonic crossfade
            const double wave=.5+.5*std::sin(cycle*.37+pulse);
            y+=mix[6]*(.89*wave*std::sin(v.half)+.86*(1-wave)*std::sin(3*v.half)
                      +.35*std::sin(b+.7*pulse));
        }
        if(mix[7]) { // Research: narrow glints moving between upper partials
            const double light=.5+.5*std::sin(cycle*1.1);
            y+=mix[7]*(.32*std::sin(a)+.53*light*std::sin(3*b)+.45*(1-light)*std::sin(5*a)
                     +.29*crest*std::sin(6*b));
        }
        if(mix[8]) // Fusion: nested phase modulation
            y+=mix[8]*(.72*std::sin(b+(.61+2*instability)*std::sin(2*a+arc*std::sin(b)))
                      +.38*std::sin(3*b+arc*std::sin(a)));
        return y;
    }

    void room(double& l,double& r,double fs,double foundation,double character,double gain) {
        // The wall occludes the organ. Air and fluorescent buzz stay on the listener's side.
        const double k=1-std::exp(-tau*270/fs);
        wallL+=k*(l-wallL);
        wallR+=k*(r-wallR);
        const double wall=character*tunnel;
        const double local=gain*wall*(.06*std::sin(2*grid)+.023*std::sin(6*grid)+.29*airHigh);
        const double low=gain*foundation*(.46*std::sin(slab)+.21*std::sin(rotor)+
            .19*std::sin(2*slab)+.11*std::sin(3*rotor)+.09*std::sin(2*grid));
        l+=wall*(.83*wallL-l)+low+local;
        r+=wall*(.83*wallR-r)+low+local;
    }
};
