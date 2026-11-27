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
 const Vec positions[15]={{0,-500,0},{-100,-500,0},{-100,-260,30},{-100,0,0},
  {100,-500,0},{100,-260,30},{100,0,0},{0,-650,0},{180,-700,0},{180,-460,0},{180,-250,0},
  {-180,-700,0},{-180,-460,0},{-180,-250,0},{0,-850,0}};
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
  g_scenePose={0,-850,0};g_bodyVisualOffset=g_bodyWallOffset={};g_haveManualInput=false;
  g_groundEye.Reset();ResetBodyFollower();g_autoBodyCalibration.pending=false;
  g_bodySkinScope=true;g_renderArm=-1;g_pistolBodyScope=armed;g_shadowDll=nullptr;fraction=256;
  worldCameraValid=true;std::memset(worldCameraPos,0,sizeof(worldCameraPos));
  VR().m_system=reinterpret_cast<vr::IVRSystem*>(uintptr_t(1));VR().m_poseValid=true;Head(0);
  VR().RecenterFirstPersonHead();testCalibration={};testCalibration.gripForwardMetres=testCalibration.raiseMetres=testCalibration.rightMetres=0;
  for(int hand=0;hand<2;++hand) {VR().m_controllerPoseValid[hand]=true;VR().m_rawControllerPose[hand]=VR().m_rawHeadPose;}

  trackingtest::Clock clock;
  Frame beforeStand[15]{},finishedStand[15]{};int beforeEye=0;float firstHip=0;
  auto& state=*reinterpret_cast<int16_t*>(itemMemory+off::item_anim_state);
  auto& goal=*reinterpret_cast<int16_t*>(itemMemory+off::item_goal_state);
  config.firstPersonRoomscaleMove=config.firstPersonBodyFollowsHead=false;
  g_stanceEye.Reset();g_groundEye.valid=true;g_groundEye.local={0,-850,0};g_groundEye.bodyLocal={};
  g_torsoSurface.Add(object,1,{-140,-190,-80},{140,100,40},200);
  TorsoEnvelope actual;actual.measured=true;
  actual.centre=Scale(Add(g_torsoSurface.low,g_torsoSurface.high),.5f);
  actual.radius=Scale(Sub(g_torsoSurface.high,g_torsoSurface.low),.5f);
  for(int hand=0;hand<2;++hand) {
   auto& h=VR().m_rawControllerPose[hand];h.m[0][3]+=(hand ? .18f : -.18f);h.m[1][3]-=.45f;h.m[2][3]-=.3f;
  }
  for(int step=0;step<180;++step) {
   clock.Advance(1./90.);++VR().m_poseSerial;
   state=goal=step>=30 && step<90 ? 71 : 2;
   PHD_3DPOS camera{};Check(Anchor(camera),"crouch fixture anchors the production camera");g_scenePose=camera;
   // The renderer republishes outfit bounds after an item/level reset.
   g_torsoSurface.Add(object,1,{-140,-190,-80},{140,100,40},200);
   Check(Detour_GetJoints(itemMemory,palette,0)==count,"crouch recovery returns complete production palette");
   Frame posed[15]{};for(int j=0;j<count;++j) posed[mapping[j]]=Multiply(ReadRows(palette+j*12),bind[mapping[j]]);
   if(step>=90) {
    Check(g_torsoClearance.after+.0001f>=std::min(1.f,g_torsoClearance.before),
      "standing correction cannot worsen measured neck overlap during or after the camera rise");
    locomotion::Vec view{};VR().FirstPersonViewOffset(view.x,view.z);
    view=locomotion::Rotate(view,g_headingBase)*LiveWorldUnitsPerMetre();
    const Vec eye{camera.x_pos+view.x,camera.y_pos+VR().FirstPersonVerticalOffset()*LiveWorldUnitsPerMetre(),camera.z_pos+view.z};
    Check(actual.Clearance(posed[7],eye,LiveWorldUnitsPerMetre()*.05f)+.0001f>=std::min(1.f,g_torsoClearance.after),
      "final tracked-arm pose retains the standing neck clearance");
   }
   if(step==89) {std::memcpy(beforeStand,posed,sizeof(posed));beforeEye=camera.y_pos;}
   if(step==90) {
    firstHip=posed[0].origin.y;
    Check(std::abs(camera.y_pos-beforeEye)<=1,"standing does not snap the camera to full height");
   }
   if(step==104) {
    Check(camera.y_pos<beforeEye-100 && camera.y_pos>-800,"camera is partway through its eased standing rise");
    Check(posed[0].origin.y<firstHip-30,"body rises during the same camera transition");
   }
   if(step>90 && step<118) {
    Check(BodyControllersStationary(),"crouch recovery fixture keeps both controllers stationary");
    Check(g_torsoClearance.valid && g_torsoClearance.serial==VR().PoseSerial(),
      "standing neck clearance updates during the rise even when controller holding is active");
   }
   if(step==135) std::memcpy(finishedStand,posed,sizeof(posed));
   if(step>150) Check(std::fabs(posed[0].origin.y-finishedStand[0].origin.y)<1,"body cannot continue climbing after the standing camera settles");
   if(step>=90) Check(std::fabs(VisualBodyPostureDrop(itemMemory)-std::max(0.f,float(camera.y_pos+850))/1000.f)<.002f,
     "standing posture shares the rendered stance height");
  }
 }
 VR().m_system=nullptr;
 std::printf("PASS: %d production crouch camera/body checks (TR4/5)\n",checks);
}
