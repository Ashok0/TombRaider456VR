#define main UnusedFullFirstPersonSuite
#include "first_person_tests.cpp"
#undef main
namespace tr { void VRMenuShutdown() {} }
int main() {
 using namespace tr;using namespace tr::motiongun;using namespace tr::firstperson;
 g_boundBase=reinterpret_cast<uint64_t>(GetModuleHandleW(nullptr));
 const auto rva=[](const void* p){return uint32_t(reinterpret_cast<uint64_t>(p)-g_boundBase);};
 dll.lara=rva(laraMemory);dll.laraItem=rva(&laraItem);dll.camera=rva(cameraMemory);
 dll.input=rva(&actionInput);dll.analogInput=rva(analogMemory);dll.frameFrac=rva(&fraction);
 dll.getJointAbsPositionLerp=rva(reinterpret_cast<void*>(&FakeBodyJoint));g_boundDll=&dll;
 alignas(16) static uint8_t object[off::object_stride]{};dll.objects=rva(object);
 MotionDll motion{};motion.app=rva(&motionApp);g_motionDll=&motion;g_motionHooksReady=true;
 g_hGetJoints.m_trampoline=reinterpret_cast<void*>(&FakeSkinJoints);
 const Vec positions[15]={{0,-900,0},{-100,-900,0},{-100,-450,0},{-100,0,0},
  {100,-900,0},{100,-450,0},{100,0,0},{0,-1200,0},{180,-1250,0},{180,-970,0},{180,-720,0},
  {-180,-1250,0},{-180,-970,0},{-180,-720,0},{0,-1500,0}};
 float fixture[33*12]{},palette[33*12]{},poses[33*12]{};int32_t mapping[33]{};Frame bind[15]{};
 for(int j=0;j<15;++j) {
  bind[j]={IdentityBasis(),positions[j]};bodyJointWorld[j]=positions[j];
  auto* m=reinterpret_cast<float*>(object+1676)+j*16;
  m[0]=m[5]=m[10]=m[15]=1;m[12]=-positions[j].x;m[13]=-positions[j].y;m[14]=-positions[j].z;
  WriteRows({IdentityBasis(),{}},fixture+j*12);
 }
 skinFixture=fixture;
 for(int count:{15,33}) for(int which:{0,1}) for(bool armed:{false,true}) {
  skinFixtureCount=count;
  auto* geom=object+off::object_geom;
  *reinterpret_cast<int32_t*>(geom+28)=count==15 ? 0 : count;
  *reinterpret_cast<int32_t**>(geom+48)=mapping;*reinterpret_cast<float**>(geom+72)=poses;
  for(int i=0;i<count;++i) {
   const int joint=count==15 ? i : (i*7)%15;mapping[i]=joint;
   Frame inverse{};Inverse(bind[joint],inverse);
   auto raw=inverse;
   for(int r=0;r<3;++r) {raw.basis.r[r][1]=inverse.basis.r[r][2];raw.basis.r[r][2]=-inverse.basis.r[r][1];}
   WriteRows(raw,poses+i*12);WriteRows({IdentityBasis(),{}},fixture+i*12);
  }
  config=Config{};config.enabled=config.firstPerson=config.firstPersonMotionGuns=true;
  config.firstPersonFullBodyIK=config.firstPersonUnarmedIK=true;config.firstPersonBodyScale=1;
  config.firstPersonBodyForwardCm=0;config.firstPersonAnchorX=config.firstPersonAnchorY=config.firstPersonAnchorZ=0;
  config.positionalTracking=config.firstPersonHeadTranslation=true;
  game=dll.game=which;std::memset(itemMemory,0,sizeof(itemMemory));std::memset(laraMemory,0,sizeof(laraMemory));
  *reinterpret_cast<int16_t*>(itemMemory+off::item_hit_points)=1000;
  *reinterpret_cast<int16_t*>(itemMemory+off::item_anim_state)=*reinterpret_cast<int16_t*>(itemMemory+off::item_goal_state)=2;
  *reinterpret_cast<int16_t*>(laraMemory+off::lara_vehicle)=which==0 ? -1 : 0;
  *reinterpret_cast<int16_t*>(laraMemory+2)=armed ? 4 : 0;*reinterpret_cast<int16_t*>(laraMemory+4)=1;
  *reinterpret_cast<uint32_t*>(itemMemory+off::item_mesh_bits)=0x3fff;
  appMemory[0x9e4]=1;water=0;cutseq=cutseqNumber=cutseqTransition=spotCamera=0;
  g_active=g_runtimeEnabled=g_haveHeading=g_scenePoseValid=true;g_headingItem=itemMemory;g_headingBase=0;
  g_scenePose={0,-1500,0};g_bodyVisualOffset=g_bodyWallOffset={};g_haveManualInput=false;
  g_groundEye.Reset();ResetBodyFollower();g_autoBodyCalibration.pending=false;
  g_bodySkinScope=true;g_renderArm=-1;g_pistolBodyScope=armed;g_shadowDll=nullptr;fraction=256;
  worldCameraValid=true;std::memset(worldCameraPos,0,sizeof(worldCameraPos));
  VR().m_system=reinterpret_cast<vr::IVRSystem*>(uintptr_t(1));VR().m_poseValid=true;Head(0);
  VR().RecenterFirstPersonHead();testCalibration={};testCalibration.gripForwardMetres=testCalibration.raiseMetres=testCalibration.rightMetres=0;
  for(int hand=0;hand<2;++hand) {VR().m_controllerPoseValid[hand]=true;VR().m_rawControllerPose[hand]=VR().m_rawHeadPose;}
  trackingtest::Clock clock;Frame start[15]{},last[15]{};
  const auto scene=g_scenePose;
  const auto itemBefore=std::string(reinterpret_cast<char*>(itemMemory),sizeof(itemMemory));
  for(int step=0;step<=180;++step) {
   clock.Advance(1./90.);++VR().m_poseSerial;
   for(int hand=0;hand<2;++hand) {
    auto& p=VR().m_rawControllerPose[hand];
    p.m[0][3]=VR().m_rawHeadPose.m[0][3]+(hand ? .18f : -.18f);
    p.m[1][3]=VR().m_rawHeadPose.m[1][3]-.25f;
    p.m[2][3]=VR().m_rawHeadPose.m[2][3]-(.35f+step*.002f);
   }
   Check(FullBodyIKReady(),"reach fixture uses live full-body IK");
   Check(Detour_GetJoints(itemMemory,palette,0)==count,"production draw supplies the complete body");
   Frame posed[15]{};for(int j=0;j<count;++j) posed[mapping[j]]=Multiply(ReadRows(palette+j*12),bind[mapping[j]]);
   if(step==0) std::memcpy(start,posed,sizeof(start));
   for(int hand=0;hand<2;++hand) {
    Frame wrist{};Basis controller{};Check(BuildControllerWrist(hand,wrist,controller),"controller target remains available");
    const int first=hand ? 8 : 11;
    Check(Length(Sub(posed[first+2].origin,wrist.origin))<.03f,"rendered hand reaches controller at every extension");
    Frame inverse{};Inverse(start[7],inverse);
    Check(Length(Sub(posed[first].origin,Transform(Multiply(posed[7],inverse),start[first].origin)))<.05f,
          "rendered shoulder follows its chest socket");
   }
   for(int j=0;j<7;++j) Check(Length(Sub(posed[j].origin,start[j].origin))<.05f,"reaching never drags hips or feet");
   if(step>0) Check(Length(Sub(posed[7].origin,last[7].origin))<2,"production reach moves the chest continuously");
   if(step==180) Check(Length(Sub(posed[7].origin,start[7].origin))>5,"production overreach activates torso assistance");
   std::memcpy(last,posed,sizeof(last));
  }
  Check(!std::memcmp(&scene,&g_scenePose,sizeof(scene)) && itemBefore==std::string(reinterpret_cast<char*>(itemMemory),sizeof(itemMemory)),
        "visual reach cannot change the camera or native collision/animation state");
  g_active=false;Detour_GetJoints(itemMemory,palette,0);
  Check(!std::memcmp(palette,fixture,count*12*sizeof(float)),"third person restores native mesh with no reach assistance");
 }
 VR().m_system=nullptr;
 std::printf("PASS: %d production torso reach checks (TR4/5, unarmed/pistols)\n",checks);
}
