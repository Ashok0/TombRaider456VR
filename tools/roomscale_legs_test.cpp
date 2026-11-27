#define main UnusedFullFirstPersonSuite
#include "first_person_tests.cpp"
#undef main
namespace tr { void VRMenuShutdown() {} }
int main() {
 using namespace tr;using namespace tr::motiongun;using namespace tr::firstperson;
 for(int hz:{60,90,120}) for(int mode:{0,1,2}) {
  BodyFollower follower;firstperson::BodyFollowSettings settings;settings.yawSlack=0;
  for(int n=0;n<hz*3;++n) {
   const float turn=n*.4f/hz;
   const bool stickWalking=mode==2;
   const Vec root=stickWalking ? Vec{0,0,n*.2f/hz} : Vec{};
   follower.Update(n,1.+n/double(hz),mode==0?turn:0,mode==1?turn:0,0,
    root,root,stickWalking,settings,{},false,true);
   Check(follower.stepWeight==0 && follower.phase==0,
    "stick turns, physical turns in place and stick walking cannot create an extra roomscale gait");
  }
 }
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
 for(int count:{15,33}) for(int which:{0,1}) for(bool armed:{false,true}) for(int hz:{60,90,120}) for(int direction:{0,1,2,3}) {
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

  config.firstPersonRoomscaleMove=true;config.firstPersonBodyFollowsHead=false;
  dll.getCollisionInfo=rva(reinterpret_cast<void*>(&FakeCollision));
  dll.getFloor=rva(reinterpret_cast<void*>(&FakeFloor));dll.getHeight=rva(reinterpret_cast<void*>(&FakeHeight));
  dll.itemNewRoom=rva(reinterpret_cast<void*>(&FakeNewRoom));collisionMode=0;
  g_stanceEye.Reset();g_dragPrevious=g_dragCurrent=g_dragShown={};g_previousBody={};
  g_headingLevel=0;g_shifted=false;
  auto& pos=*reinterpret_cast<PHD_3DPOS*>(itemMemory+off::item_pos);
  auto& prev=*reinterpret_cast<PHD_3DPOS*>(itemMemory+off::item_pos_prev);
  g_groundEye.valid=true;g_groundEye.local={0,-850,0};g_groundEye.bodyLocal={};
  const Vec travel=direction==0 ? Vec{0,0,1} : direction==1 ? Vec{0,0,-1} : direction==2 ? Vec{1,0,0} : Vec{-1,0,0};
  vr::HmdMatrix34_t startHead=VR().m_rawHeadPose,startHands[2]{};
  for(int hand=0;hand<2;++hand) {
   auto& h=VR().m_rawControllerPose[hand];h.m[0][3]+=(hand ? .18f : -.18f);h.m[1][3]-=.45f;h.m[2][3]-=.3f;
   startHands[hand]=h;
  }
  trackingtest::Clock clock;
  float minY[2]={INFINITY,INFINITY},maxY[2]={-INFINITY,-INFINITY};int leftLift=0,rightLift=0;
  Frame settled[15]{};
  for(int n=0;n<hz*8;++n) {
   clock.Advance(1./hz);++VR().m_poseSerial;
   // One second stationary, four seconds walking, then three seconds stopped.
   const float distance=std::clamp((n-hz)/float(hz),0.f,4.f)*.25f;
   VR().m_rawHeadPose=startHead;VR().m_rawHeadPose.m[0][3]+=travel.x*distance;VR().m_rawHeadPose.m[2][3]-=travel.z*distance;
   if(n>hz*7) VR().m_rawHeadPose.m[0][3]+=.06f*std::sin((n-hz*7)*3.f/hz);
   for(int hand=0;hand<2;++hand) {
    VR().m_rawControllerPose[hand]=startHands[hand];
    VR().m_rawControllerPose[hand].m[0][3]+=travel.x*distance;VR().m_rawControllerPose[hand].m[2][3]-=travel.z*distance;
   }
   prev=pos;g_dragPrevious=g_dragCurrent;DragBody(itemMemory);
   for(int j=0;j<15;++j) bodyJointWorld[j]=Add(positions[j],{float(pos.x_pos),float(pos.y_pos),float(pos.z_pos)});
   PHD_3DPOS camera{};Check(Anchor(camera),"roomscale fixture anchors camera");g_scenePose=camera;
   const auto nativeBefore=std::string(reinterpret_cast<char*>(itemMemory),sizeof(itemMemory));
   const auto sceneBefore=g_scenePose;float neutralBefore[3];
   std::memcpy(neutralBefore,VR().m_firstPersonNeutral,sizeof(neutralBefore));
   Check(Detour_GetJoints(itemMemory,palette,0)==count,"roomscale gait returns full production palette");
   Frame posed[15]{};for(int j=0;j<count;++j) posed[mapping[j]]=Multiply(ReadRows(palette+j*12),bind[mapping[j]]);
   Check(nativeBefore==std::string(reinterpret_cast<char*>(itemMemory),sizeof(itemMemory)),"rendered steps cannot mutate native animation or collision root");
   Check(!std::memcmp(&sceneBefore,&g_scenePose,sizeof(sceneBefore)),"rendered steps cannot bob or move camera");
   Check(!std::memcmp(neutralBefore,VR().m_firstPersonNeutral,sizeof(neutralBefore)),"rendered steps cannot change tracking calibration");
   for(int first:{1,4}) for(int joint=first;joint<first+2;++joint)
    Check(std::fabs(Length(Sub(posed[joint+1].origin,posed[joint].origin))-Length(Sub(positions[joint+1],positions[joint])))<.05f,"stepping preserves thigh and shin lengths");
   if(n>hz*2 && n<hz*5) {
    Check(g_torsoPose.planted,"roomscale leg animation retains the stable standing torso and stance reference");
    if(n%(hz/4)==0) {
     const auto renderOffset=g_controllerBodyAnchor.renderOffset;
     g_controllerBodyAnchor.renderOffset.x+=.25f;
     g_controllerBodyAnchor.renderOffset.z-=.1f;
     float centered[33*12]{};Detour_GetJoints(itemMemory,centered,0);
     g_controllerBodyAnchor.renderOffset=renderOffset;
     for(int j=0;j<count;++j) if(mapping[j]==0) {
      const auto hip=Multiply(ReadRows(centered+j*12),bind[0]);
      Check(std::fabs(hip.origin.y-posed[0].origin.y)<.001f,
       "large final turn-centering corrections cannot lower body height beneath the camera");
     }
     Check(!std::memcmp(&sceneBefore,&g_scenePose,sizeof(sceneBefore)),"turn centering cannot change camera height");
     config.firstPersonRoomscaleMove=false;
     float noSteps[33*12]{};Detour_GetJoints(itemMemory,noSteps,0);
     config.firstPersonRoomscaleMove=true;
     for(int j=0;j<count;++j) if(mapping[j]==0 || mapping[j]>=7)
      for(int k=0;k<12;++k) Check(std::fabs(noSteps[j*12+k]-palette[j*12+k])<.02f,
       "roomscale foot lift cannot change pelvis, torso, head or tracked arm position/rotation");
    }
    Check(g_bodyFollower.stepWeight>.2f,"physical translation drives walking weight");
    Check(Dot(g_bodyFollower.stepDirection,travel)>.95f,"leg swing follows forward, backward and sideways travel");
    for(int leg=0;leg<2;++leg) {const float y=posed[leg ? 6 : 3].origin.y;minY[leg]=std::min(minY[leg],y);maxY[leg]=std::max(maxY[leg],y);}
    leftLift+=posed[3].origin.y<posed[6].origin.y-10;rightLift+=posed[6].origin.y<posed[3].origin.y-10;
   }
   if(n==hz*7) std::memcpy(settled,posed,sizeof(posed));
   if(n>hz*7) {
    Check(g_bodyFollower.stepWeight==0 && g_torsoPose.planted,"stopping settles the gait; head-only leaning cannot restart it");
    for(int foot:{3,6}) Check(Length(Sub(posed[foot].origin,settled[foot].origin))<.05f,"settled feet do not keep drifting");
   }
   const auto phase=g_bodyFollower.phase;float repeat[33*12]{};Detour_GetJoints(itemMemory,repeat,0);
   Check(g_bodyFollower.phase==phase,"repeated stereo draw cannot advance stepping phase");
   bool same=true;for(int j=0;j<count*12;++j) same=same && std::fabs(repeat[j]-palette[j])<.02f;
   Check(same,"both stereo draws use the same leg pose");
  }
  Check(leftLift>hz/3 && rightLift>hz/3,"both legs visibly alternate during roomscale walking");
  for(int leg=0;leg<2;++leg) Check(maxY[leg]-minY[leg]>20,"roomscale walking produces visible foot lift");
 }
 VR().m_system=nullptr;
 std::printf("PASS: %d production roomscale leg checks (TR4/5, 15/33 bones, both weapon states, four directions)\n",checks);
}
