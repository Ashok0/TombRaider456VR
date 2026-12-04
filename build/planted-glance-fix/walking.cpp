#include "ControllerBodyAnchor.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace tr::firstperson;
using namespace tr::motiongun;
int checks=0;
void Check(bool ok,const char* why) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
int main(int argc,char** argv) {
    Check(argc==2,"planted-foot recording supplied");
    // Actual walking while looking down, including a head glance and small
    // opposing hand noise, must still work in every direction and at low speed.
    for(int hz:{60,90,120}) for(float speed:{.02f,.2f,.6f}) for(int direction=0;direction<4;++direction) {
        ControllerBodyAnchor anchor;Vec start{},travel{};int permitted=0;
        for(int i=0;i<hz*5;++i) {
            const float elapsed=std::max(0.f,float(i)/hz-1.f),yaw=.2f*std::sin(elapsed);
            const Vec forward=YawVector({0,-.9f,std::sqrt(.19f)},yaw);
            travel=YawVector({0,0,speed*elapsed},direction*1.5707963f);
            const Vec eye=Add(Add({0,1.7f,0},Scale(Flat(forward),.15f)),travel);
            const float noise=.0005f*std::sin(i*.13f);
            anchor.Update(i+1,1.+i/double(hz),eye,Add(travel,{-.2f+noise,1.4f,.3f}),
                Add(travel,{.2f-noise,1.4f,.3f}),0,0,true,false,yaw,.15f,forward);
            if(!i) start=anchor.head;
            if(anchor.translating) ++permitted;
        }
        if(permitted<=hz*2) std::printf("walking hz=%d speed=%.3f direction=%d accepted=%d error=%.4f\n",hz,speed,direction,permitted,Length(Flat(Sub(Sub(anchor.head,start),travel))));
        Check(permitted>hz*2,"slow and normal walking remain responsive during downward glances");
        Check(Length(Flat(Sub(Sub(anchor.head,start),travel)))<.03f,"walking consumes confirmed travel without a new large deadzone");
    }
    std::printf("PASS: %d planted glance travel checks\n",checks);
}
