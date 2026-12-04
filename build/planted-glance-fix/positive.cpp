#include "ControllerBodyAnchor.h"
#include <cstdio>
#include <cstdlib>
using namespace tr::firstperson;using namespace tr::motiongun;
void Check(bool b,const char* s){if(!b) std::printf("FAIL %s\n",s);}
#include "close_hands_motion_regression.inl"
int main(){TestCloseHandsRecordedMotion();ControllerBodyAnchor a; InspectionTravelEvidence e;bool prior=false;float lo=99,hi=-99;
for(auto s:CloseHandsCapture()){bool evidence=e.Update(Sub(s.eye,Scale(Flat(s.forward),.15f)),s.left,s.right,s.time,std::atan2(s.forward.x,s.forward.z));a.Update(s.frame,s.time,s.eye,s.left,s.right,s.base,s.body,true,false,s.yaw,.15f,s.forward,std::max(0.f,s.neutralY-s.eye.y));double t=s.time-CloseHandsCapture()[0].time;
if(t>=16.5&&t<19.5){lo=std::min(lo,a.head.x);hi=std::max(hi,a.head.x);if(s.frame%10==0)std::printf("T %.2f evidence=%d move=%d held=%d z=%.3f eye=%.3f pitch=%.2f\n",t,evidence,a.translating,a.held,a.head.x,s.eye.x,s.forward.y);}}
printf("RANGE %.3f\n",hi-lo);}
