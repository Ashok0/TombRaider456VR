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
 for(int count:{15,33}) for(int which:{0,1}) for(bool armed:{false,true}) for(int hz:{60,90,120}) {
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
  config.firstPersonFullBodyIK=config.firstPersonUnarmedIK=true;config.firstPersonBodyScale=0;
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

  config.firstPersonRoomscaleMove=false;config.firstPersonBodyFollowsHead=false;
  g_autoBodyCalibration={};g_autoBodyCalibration.level=0;g_autoBodyCalibration.water=0;
  g_stanceEye.Reset();g_headingLevel=0;g_previousBody={};
  g_groundEye.valid=true;g_groundEye.local={0,-850,0};g_groundEye.bodyLocal={};
  g_torsoSurface.Add(object,1,{-90,-80,-60},{90,40,60},100);
  trackingtest::Clock clock;Frame posed[15]{};
  float originYaw=0,originY=0,headRoll=0,standingY=0;
  auto tracking=[&](float pitch) {
   Head(originYaw,pitch);
   for(int r=0;r<3;++r) {
    auto& row=VR().m_rawHeadPose.m[r];const float x=row[0],y=row[1];
    row[0]=x*std::cos(headRoll)+y*std::sin(headRoll);
    row[1]=-x*std::sin(headRoll)+y*std::cos(headRoll);
   }
   VR().m_rawHeadPose.m[0][3]=3;VR().m_rawHeadPose.m[2][3]=-4;
   // Looking down (or rolling) lowers the eyes around the neck by the same
   // eye-to-neck arc the posture gate and the System calibration use.
   const auto& m=VR().m_rawHeadPose.m;
   const float eyeDip=VRSystem::kLevelEyeNeckY-(.08f*m[1][1]-.12f*m[1][2]);
   VR().m_rawHeadPose.m[1][3]=1.7f+originY+standingY-eyeDip;
   VR().m_headFromTracking=InvertRigid(FromHmd(VR().m_rawHeadPose));
   for(int hand=0;hand<2;++hand) {
    const auto offset=YawVector({hand ? .18f : -.18f,0,.3f},originYaw);
    auto& p=VR().m_rawControllerPose[hand];p=VR().m_rawHeadPose;
    p.m[0][3]=3+offset.x;p.m[1][3]=1.25f+originY;p.m[2][3]=-4-offset.z;
    VR().m_controllerPoseValid[hand]=true;
   }
  };
  auto render=[&]() {
   clock.Advance(1./hz);++VR().m_poseSerial;
   PHD_3DPOS camera{};UpdateSceneCamera(camera);
   Check(g_active && g_scenePoseValid,"runtime reset fixture remains in first person");
   Check(Detour_GetJoints(itemMemory,palette,0)==count,"runtime recenter retains full body IK");
   for(int j=0;j<count;++j) posed[mapping[j]]=Multiply(ReadRows(palette+j*12),bind[mapping[j]]);
  };
  tracking(0);VR().RecenterFirstPersonHead();
  for(int n=0;n<hz;++n) render();
  Check(g_bodySize.valid && g_bodySize.torsoFitted && g_groundTorso.valid,"new-game fixture establishes body size and upright torso fit");
  const auto goodSize=g_bodySize;const auto goodTorso=g_groundTorso;
  Frame initial[15]{};std::memcpy(initial,posed,sizeof(initial));
  const int initialEye=g_scenePose.y_pos;
  const auto nativePosition=*reinterpret_cast<PHD_3DPOS*>(itemMemory+off::item_pos);
  for(int cycle=0;cycle<4;++cycle) {
   // Alternate upright/downward resets, including paired seated/standing
   // notifications on successive frames and translated runtime floor origins.
   const bool lookingDown=cycle==0,tilted=cycle==2;
   headRoll=tilted ? -.5f : 0;
   tracking(lookingDown ? -1.1f : 0);
   const float heightBefore=VR().FirstPersonVerticalOffset();
   const float postureBefore=VR().FirstPersonPostureDrop();
   const auto viewBefore=InvertRigid(VR().HeadView());
   vr::VREvent_t event{};event.eventType=cycle%2 ? vr::VREvent_SeatedZeroPoseReset : vr::VREvent_StandingZeroPoseReset;
   VR().HandleRuntimeEvent(event);originYaw-=.4f;originY+=.4f;tracking(lookingDown ? -1.1f : 0);VR().ApplyRuntimeRecenter();
   Check(g_bodySize.factor==goodSize.factor && g_bodySize.eyeGap==goodSize.eyeGap &&
    !std::memcmp(&g_groundTorso,&goodTorso,sizeof(goodTorso)),"first System reset preserves established proportions and upright torso instead of capturing a tilted frame");
   Check(std::fabs(VR().FirstPersonVerticalOffset()-heightBefore)<.0001f,
    "System reset preserves the existing eye height immediately, including looking down");
   Check(std::fabs(VR().FirstPersonPostureDrop()-postureBefore)<.0001f,
    "System reset preserves the standing neck reference rather than treating a nod as calibration");
   Check(std::fabs(InvertRigid(VR().HeadView()).r[1][3]-viewBefore.r[1][3])<.1f,
    "actual rendered head view retains its vertical position on the reset frame");
   for(int hand=0;hand<2;++hand) {
    float right,down,forward;VR().FirstPersonControllerOffset(hand,right,down,forward);
    Check(std::fabs(down-.45f)<.0001f,"controller height retains the same standing neutral as the camera");
   }
   render();VR().HandleRuntimeEvent(event);VR().ApplyRuntimeRecenter();
   for(int n=0;n<hz/2;++n) {
    tracking(lookingDown ? -1.1f : 0);render();
    Check(std::fabs(VR().FirstPersonVerticalOffset()-heightBefore)<.0001f,
     "height stays correct while inspecting Lara without waiting to look upright");
   }
   headRoll=0;
   tracking(0);
   for(int n=0;n<hz;++n) {tracking(0);render();}
   Check(std::fabs(VR().FirstPersonVerticalOffset())<.0001f,
    "one or repeated System resets finish at the same upright tracking height");
   Check(g_bodySize.factor==goodSize.factor && g_bodySize.eyeGap==goodSize.eyeGap &&
    !std::memcmp(&g_groundTorso,&goodTorso,sizeof(goodTorso)),"repeated resets cannot change body scale or store a left tilt");
   Check(g_scenePose.y_pos==initialEye && std::fabs(posed[0].origin.y-initial[0].origin.y)<.5f,
    "recalibration reproduces new-game camera and body height");
   // The standing pose filter intentionally leaves a 3 mm settling deadzone.
   Check(std::fabs(posed[7].origin.y-initial[7].origin.y)<=3.01f,"recalibration keeps the original camera-to-chest height within the standing filter deadzone");
   const auto up=Transform(posed[7].basis,{0,1,0}),before=Transform(initial[7].basis,{0,1,0});
   // Looking down may retain a forward clearance bend; it must not add roll.
   Check(std::fabs(up.x-before.x)<.01f && up.y>0,"first and second recalibration cannot introduce left or right torso tilt");
   Check(!std::memcmp(&nativePosition,itemMemory+off::item_pos,sizeof(nativePosition)),"System calibration cannot move Lara's collision root");
  }
  {
   // The player now stands 25 cm taller than the calibration (stood up from a
   // chair, or calibrated slouching). The System button takes the new height.
   standingY=.25f;tracking(0);render();
   // HeightDrop is in tracking space (FirstPersonVerticalOffset follows FlipViewY).
   Check(std::fabs(VR().FirstPersonHeightDrop()+.25f)<.0001f,"standing taller is seen before the press");
   vr::VREvent_t event{};event.eventType=vr::VREvent_StandingZeroPoseReset;
   VR().HandleRuntimeEvent(event);tracking(0);VR().ApplyRuntimeRecenter();
   Check(std::fabs(VR().FirstPersonVerticalOffset())<.0001f && std::fabs(VR().FirstPersonPostureDrop())<.0001f,
    "System button recalibrates Lara's standing height at the current head");
   // Pressed again while looking down at Lara: the level-gaze height is kept.
   tracking(-1.1f);VR().HandleRuntimeEvent(event);tracking(-1.1f);VR().ApplyRuntimeRecenter();
   Check(std::fabs(VR().FirstPersonPostureDrop())<.0001f,"looking-down press does not calibrate a shorter Lara");
   tracking(0);
   Check(std::fabs(VR().FirstPersonVerticalOffset())<.0001f,"after a looking-down press, looking up lands on the standing height");
   Check(g_bodySize.factor==goodSize.factor && g_bodySize.eyeGap==goodSize.eyeGap,"height calibration keeps Lara's fitted proportions");
   standingY=0;
  }
#ifdef BODY_POSITION_REGRESSION
  // Exercise the final native palette with a nonzero calibrated camera/root
  // separation. Detector-only tests miss the yaw-dependent subtraction here.
  g_groundEye.bodyLocal={0,144};ResetBodyFollower(true);
  config.firstPersonBodyFollowsHead=true;
  Vec plantedHip{};float plantedHeight=0;const float startYaw=originYaw;
  const auto neckArc=[&]() {
   // Physical eye travels around the neck when the head rotates. Preserve the
   // fixture's vertical samples so existing camera-height checks stay intact.
   auto& p=VR().m_rawHeadPose;
   p.m[0][3]+=-.15f*p.m[0][2]+.08f*p.m[0][1];
   p.m[2][3]+=-.15f*p.m[2][2]+.08f*p.m[2][1];
   VR().m_headFromTracking=InvertRigid(FromHmd(p));
  };
  vr::HmdMatrix34_t parkedHands[2]{};
  for(int n=0;n<hz*7;++n) {
   const float t=n/float(hz);
   originYaw=startYaw+(t<5 ? t*.8f : 4.f+.5f*std::sin((t-5)*3));
   tracking(0);neckArc();
   if(n==hz*5-1) for(int hand=0;hand<2;++hand) parkedHands[hand]=VR().m_rawControllerPose[hand];
   if(n>=hz*5) for(int hand=0;hand<2;++hand) VR().m_rawControllerPose[hand]=parkedHands[hand];
   render();
   if(n==0){plantedHip=posed[0].origin;plantedHeight=g_scenePose.y_pos;}
   if(Length(Flat(Sub(posed[0].origin,plantedHip)))>=.1f) std::printf("position fixture game=%d bones=%d armed=%d hz=%d n=%d hip=(%.3f,%.3f) first=(%.3f,%.3f) scene=(%d,%d) anchor=(%.5f,%.5f) move=%d turn=%d yaw=%.3f origin=%.3f model=(%.1f,%.1f)\n",which,count,armed,hz,n,posed[0].origin.x,posed[0].origin.z,plantedHip.x,plantedHip.z,g_scenePose.x_pos,g_scenePose.z_pos,g_controllerBodyAnchor.head.x,g_controllerBodyAnchor.head.z,g_controllerBodyAnchor.translating,g_controllerBodyAnchor.rotating,g_bodyFollower.yaw,g_controllerBodyAnchor.positionYaw,g_groundEye.bodyLocal.x,g_groundEye.bodyLocal.z);
   Check(Length(Flat(Sub(posed[0].origin,plantedHip)))<.1f,"actual rendered pelvis stays planted through physical rotation and immediate glances");
   Check(g_scenePose.y_pos==plantedHeight,"position ownership cannot change standing camera height");
  }
  // Look down and across both sides with the same physical neck center.
  for(int n=0;n<hz*4;++n) {
   const float t=n/float(hz);originYaw=startYaw+4.f+.7f*std::sin(t*3);
   headRoll=.25f*std::sin(t*2);tracking(-.9f-.4f*std::sin(t));neckArc();render();
   Check(Length(Flat(Sub(posed[0].origin,plantedHip)))<.1f,
         "final mesh remains planted when looking down/across sides with head roll");
   Check(g_scenePose.y_pos==plantedHeight,"neck pivot never changes scene camera height");
  }
  headRoll=0;tracking(0);neckArc();render();
  // Under the headset-following policy, lateral HMD displacement must move
  // the final mesh once, even with stationary controllers and no native walk.
  const Vec startHip=posed[0].origin;
  for(int n=0;n<hz*2;++n) {
   tracking(0);neckArc();
   VR().m_rawHeadPose.m[0][3]+=.4f*std::min(1.f,n/float(hz));
   VR().m_headFromTracking=InvertRigid(FromHmd(VR().m_rawHeadPose));
   for(int hand=0;hand<2;++hand) VR().m_rawControllerPose[hand]=parkedHands[hand];
   render();
   Check(g_scenePose.y_pos==plantedHeight,"horizontal roomscale cannot raise the camera");
  }
  const auto displacement=locomotion::Rotate({.4f,0},g_headingBase)*LiveWorldUnitsPerMetre();
  Check(std::fabs(posed[0].origin.x-startHip.x-displacement.x)<1.f &&
        std::fabs(posed[0].origin.z-startHip.z-displacement.z)<1.f,
        "final mesh follows 40 cm headset sidestep exactly once with parked controllers");
  // Recover the final camera-to-pelvis vector in physical tracking space.
  // That vector cannot depend on the history of virtual turns or walking.
  const auto relativeBody=[&]() {
   locomotion::Vec view{};VR().FirstPersonViewOffset(view.x,view.z);
   const auto world=locomotion::Rotate(view,g_headingBase)*LiveWorldUnitsPerMetre();
   return locomotion::Rotate({g_scenePose.x_pos+world.x-posed[0].origin.x,
       g_scenePose.z_pos+world.z-posed[0].origin.z},-g_headingBase);
  };
  originYaw=startYaw+.7f;headRoll=.25f;tracking(-.9f);neckArc();
  for(int n=0;n<hz;++n)render();
  const auto bodyReference=relativeBody();
  const float headingReference=g_bodyFollower.yaw-g_bodyFollower.base;
  for(int n=0;n<hz*4;++n) {
   const float t=n/float(hz),turn=.8f/hz;
   tracking(-.9f);neckArc();
   VR().m_rawHeadPose.m[0][3]+=.3f*std::sin(t);
   VR().m_rawHeadPose.m[2][3]-=.2f*std::sin(t*.7f);
   VR().m_headFromTracking=InvertRigid(FromHmd(VR().m_rawHeadPose));
   const float oldBase=g_headingBase;g_headingBase=Wrap(g_headingBase+turn);
   g_groundEye.Resume(true,oldBase,g_headingBase,0);VR().PivotHeadFloorOffset(turn);
   render();
   const auto current=relativeBody();
   Check(locomotion::Length(current-bodyReference)<.15f,
         "final mesh centering is independent of walking and virtual turn history");
   Check(std::fabs(BodyAngle(g_bodyFollower.yaw-g_bodyFollower.base-headingReference))<.001f,
         "artificial turn does not change physical body heading");
  }
  headRoll=0;tracking(0);neckArc();for(int n=0;n<hz;++n)render();
  const auto calibratedHip=posed[0].origin;
  locomotion::Vec oldView{};VR().FirstPersonViewOffset(oldView.x,oldView.z);
  const auto oldWorldView=locomotion::Rotate(oldView,g_headingBase)*LiveWorldUnitsPerMetre();
  const locomotion::Vec calibratedEye{g_scenePose.x_pos+oldWorldView.x,g_scenePose.z_pos+oldWorldView.z};
  // Delayed startup calibration can become ready after the player has already
  // walked/turned. Updating standing height must not re-zero horizontal space.
  g_autoBodyCalibration.pending=true;g_autoBodyCalibration.waiting=false;
  for(int n=0;n<hz;++n)render();
  Check(!g_autoBodyCalibration.pending,"delayed standing calibration completes");
  Check(Length(Flat(Sub(posed[0].origin,calibratedHip)))<1.f,
        "automatic standing calibration preserves horizontal mesh center after walking/turning");
  locomotion::Vec newView{};VR().FirstPersonViewOffset(newView.x,newView.z);
  const auto newWorldView=locomotion::Rotate(newView,g_headingBase)*LiveWorldUnitsPerMetre();
  Check(locomotion::Length(locomotion::Vec{g_scenePose.x_pos+newWorldView.x,g_scenePose.z_pos+newWorldView.z}-calibratedEye)<1.f,
        "automatic standing calibration preserves horizontal camera position");
#endif
 }
 VR().m_system=nullptr;
 std::printf("PASS: %d repeated System recenter checks (TR4/5, 15/33 bones, armed/unarmed, 60/90/120 Hz)\n",checks);
}


