#include "RoomscaleMotion.h"
#include <cstdio>
#include <cstdlib>
using namespace tr::firstperson;using namespace tr::firstperson::roomscale;using namespace tr::motiongun;
void Check(bool ok,const char* why){if(!ok){std::printf("FAIL: %s\n",why);std::exit(1);}}
int main(){
 for(bool oriented:{false,true})for(float angle:{-1.2f,-.3f,0.f,.3f,1.2f})for(Vec delta:{Vec{},Vec{.2f,0,-.4f},Vec{-.3f,.1f,.2f}}){
  Pose a,b;a.point[0]={0,1.7f,0};a.point[1]={-.2f,1.2f,.3f};a.point[2]={.2f,1.2f,.3f};a.oriented=b.oriented=oriented;
  Basis r{{{std::cos(angle),0,std::sin(angle)},{0,1,0},{-std::sin(angle),0,std::cos(angle)}}};
  for(int i=0;i<3;++i){a.orientation[i]=IdentityBasis();b.orientation[i]={{{std::cos(angle),0,-std::sin(angle)},{0,1,0},{std::sin(angle),0,std::cos(angle)}}};b.point[i]=Add(Transform(r,a.point[i]),delta);}
  auto f=Fit(a,b);Check(f.error<.00001f,"known rigid transform fits positions");Check(std::fabs(Angle(f.yaw-angle))<.00001f,"fit recovers signed yaw");
  Check(Length(Sub(f.Apply({.4f,.7f,-.2f}),Add(Transform(r,{.4f,.7f,-.2f}),delta)))<.00001f,"fit transports arbitrary root correctly");
 }
 // Exercise full 3-D transforms, including the OpenVR Z reflection.
 for(bool oriented:{false,true})for(float pitch:{-.5f,.2f,1.1f})for(float roll:{-.8f,0.f,.4f}) {
  Basis pitchR{{{1,0,0},{0,std::cos(pitch),-std::sin(pitch)},{0,std::sin(pitch),std::cos(pitch)}}};
  Basis rollR{{{std::cos(roll),-std::sin(roll),0},{std::sin(roll),std::cos(roll),0},{0,0,1}}};
  Basis r{};for(int i=0;i<3;++i)for(int j=0;j<3;++j)for(int k=0;k<3;++k)r.r[i][j]+=pitchR.r[i][k]*rollR.r[k][j];
  Pose a,b;a.point[0]={.04f,1.7f,.13f};a.point[1]={-.22f,1.1f,.31f};a.point[2]={.18f,1.2f,.36f};a.oriented=b.oriented=oriented;
  for(int d=0;d<3;++d){a.orientation[d]=IdentityBasis();for(int i=0;i<3;++i)for(int j=0;j<3;++j)b.orientation[d].r[i][j]=r.r[i][j]*(i==2?-1.f:1.f)*(j==2?-1.f:1.f);b.point[d]=Add(Transform(r,a.point[d]),Vec{.2f,-.1f,.3f});}
  auto f=Fit(a,b);Check(f.error<.00001f,"tilt and roll recover full tracking-space transform");
  Check(Length(Sub(f.Apply({.1f,.7f,-.2f}),Add(Transform(r,{.1f,.7f,-.2f}),Vec{.2f,-.1f,.3f})))<.00001f,"tilted transform transports root correctly");
 }
 // A stationary common pivot explains a complete lean-and-return path,
 // while pure translation with unchanged orientations has no such pivot.
 Pose origin;origin.eye={0,1.7f,.15f};origin.point[0]={0,1.7f,0};origin.point[1]={-.2f,1.1f,.3f};origin.point[2]={.2f,1.1f,.3f};origin.oriented=true;
 for(auto& b:origin.orientation)b=IdentityBasis();
 PivotSolver planted;const Vec pivot{.1f,.8f,.05f};
 for(float angle:{.1f,.2f,.3f,.2f,.1f,0.f}) {
  Pose q=origin;Basis r{{{1,0,0},{0,std::cos(angle),-std::sin(angle)},{0,std::sin(angle),std::cos(angle)}}};
  q.eye=Add(pivot,Transform(r,Sub(origin.eye,pivot)));
  for(int d=0;d<3;++d){q.point[d]=Add(pivot,Transform(r,Sub(origin.point[d],pivot)));for(int i=0;i<3;++i)for(int j=0;j<3;++j)q.orientation[d].r[i][j]=r.r[i][j]*(i==2?-1.f:1.f)*(j==2?-1.f:1.f);}
  planted.AddPose(origin,q);
 }
 Check(planted.Solve().error<.00001f,"complete planted lean trajectory retains one stationary pivot");
 Pose shifted=origin;shifted.eye.x+=.1f;for(auto& p:shifted.point)p.x+=.1f;
 Check(StationaryPivot(origin,shifted).error>.099f,"rigid translation cannot be hidden by an orientation-only pivot fit");
 std::puts("PASS: rigid-fit translation, signed yaw, pitch/roll, orientations and root transport");
}
