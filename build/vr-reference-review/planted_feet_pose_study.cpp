#include "FirstPersonBodyIK.h"
#include <cstdio>
using namespace tr::firstperson;using namespace tr::motiongun;
int main(){
 const Vec positions[15]={{0,-500,0},{-100,-500,0},{-100,-260,30},{-100,0,0},
 {100,-500,0},{100,-260,30},{100,0,0},{0,-650,0},{180,-700,0},{180,-460,0},{180,-250,0},
 {-180,-700,0},{-180,-460,0},{-180,-250,0},{0,-850,0}};
 Frame native[15];for(int j=0;j<15;++j)native[j]={IdentityBasis(),positions[j]};
 int count=0;float maxFoot=0,maxEye=0,maxHip=0;
 for(float lateral:{-.4f,-.2f,0.f,.2f,.4f})for(float depth:{-.2f,0.f,.2f})for(float yaw:{-.8f,0.f,.8f}){
  Frame posed[15];const Vec eye=Add(native[14].origin,{lateral*500,0,depth*500});
  const auto rotation=RotationMatrix(AxisRotation({0,1,0},yaw));
  if(!SolveFollowingBody(native,native[14].origin,eye,0,rotation,{0,0,1},500,{},0,true,0,0,posed,1))return 1;
  ++count;maxEye=std::max(maxEye,Length(Sub(posed[14].origin,eye))/500);
  for(int foot:{3,6})maxFoot=std::max(maxFoot,Length(Sub(posed[foot].origin,native[foot].origin))/500);
  maxHip=std::max(maxHip,Length(Sub(posed[0].origin,native[0].origin))/500);
 }
 std::printf("Feasibility only: %d poses; maximum foot-target drift %.6f m; head-target error %.6f m; pelvis movement %.3f m\n",count,maxFoot,maxEye,maxHip);
 return maxFoot>.001f || maxEye>.001f;
}
