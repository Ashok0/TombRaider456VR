#define main UnusedFullFirstPersonSuite
#include "first_person_tests.cpp"
#undef main
namespace tr { void VRMenuShutdown() {} }
int main() {
    using namespace tr;
    g_boundBase=reinterpret_cast<uint64_t>(GetModuleHandleW(nullptr));
    const auto rva=[](const void* p){return uint32_t(reinterpret_cast<uint64_t>(p)-g_boundBase);};
    dll.lara=rva(laraMemory);dll.laraItem=rva(&laraItem);dll.camera=rva(cameraMemory);
    dll.frameFrac=rva(&fraction);dll.analogInput=rva(analogMemory);dll.input=rva(&actionInput);
    dll.getJointAbsPositionLerp=rva(reinterpret_cast<void*>(&FakeGaitJoint));dll.getCollisionInfo=0;g_boundDll=&dll;
    auto& state=*reinterpret_cast<int16_t*>(itemMemory+off::item_anim_state);
    auto& pos=*reinterpret_cast<PHD_3DPOS*>(itemMemory+off::item_pos);
    auto& prev=*reinterpret_cast<PHD_3DPOS*>(itemMemory+off::item_pos_prev);
    for(int which:{0,1}) for(int hz:{60,90,120}) for(float heading:{0.f,.8f,-2.5f})
    for(int grip:{10,30,31,75,76,77,78,79,82,83,56,57,58,59,60,61}) {
        config=Config{};config.enabled=config.firstPerson=config.firstPersonFullBodyIK=true;
        config.firstPersonMovementStabilization=config.positionalTracking=config.firstPersonHeadTranslation=true;
        config.firstPersonBodyFollowsHead=config.firstPersonRoomscaleMove=false;
        config.firstPersonAnchorX=config.firstPersonAnchorY=0;
        config.firstPersonAnchorZ=config.firstPersonInteractionAnchorZ=16;
        std::memset(itemMemory,0,sizeof(itemMemory));std::memset(laraMemory,0,sizeof(laraMemory));
        std::memset(appMemory,0,sizeof(appMemory));std::memset(cameraMemory,0,sizeof(cameraMemory));
        *reinterpret_cast<int16_t*>(itemMemory+off::item_hit_points)=1000;
        *reinterpret_cast<int16_t*>(laraMemory+off::lara_vehicle)=which==0 ? -1 : 0;
        game=dll.game=which;water=0;fraction=256;state=int16_t(grip);
        pos.y_rot=Angle(heading);prev=pos;
        ResetMovementStabilization();g_active=g_haveHeading=g_scenePoseValid=true;
        g_headingItem=itemMemory;g_headingLevel=0;g_headingBase=heading;g_previousBody={};
        VR().m_system=reinterpret_cast<vr::IVRSystem*>(uintptr_t(1));VR().m_poseValid=true;Head(0);
        VR().RecenterFirstPersonHead();
        VR().m_rawHeadPose.m[0][3]+=.25f;VR().m_rawHeadPose.m[2][3]-=.10f;
        for(int hand=0;hand<2;++hand) {
            VR().m_controllerPoseValid[hand]=true;VR().m_rawControllerPose[hand]=VR().m_rawHeadPose;
            VR().m_rawControllerPose[hand].m[0][3]+=hand ? .2f : -.2f;
            VR().m_rawControllerPose[hand].m[1][3]-=.6f;
        }
        const float neutralHeight=VR().m_firstPersonNeutral[1],yaw=VR().HeadYawRadians();
        const auto itemBefore=std::string(reinterpret_cast<char*>(itemMemory),sizeof(itemMemory));
        trackingtest::Clock clock;PHD_3DPOS camera{};
        const auto anchor=locomotion::Rotate({0,16},Radians(pos.y_rot));
        for(int n=0;n<=hz/2;++n) {
            clock.Advance(1./hz);++VR().m_poseSerial;
            // Real movement after contact must survive the origin handoff.
            const bool leaned=n>=hz/10;
            VR().m_rawHeadPose.m[0][3]=1.25f+(leaned ? .04f : 0);
            Check(Anchor(camera),"production grip camera remains available");
            locomotion::Vec view{};VR().FirstPersonViewOffset(view.x,view.z);
            const auto actual=locomotion::Vec{float(camera.x_pos),float(camera.z_pos)}+locomotion::Rotate(view,g_headingBase)*LiveWorldUnitsPerMetre();
            if(n>hz/4) {
                const auto expected=anchor+locomotion::Rotate({.04f*LiveWorldUnitsPerMetre(),0},heading);
                Check(locomotion::Length(actual-expected)<1,"hanging eye uses the native arm frame plus live head movement, without inherited ground displacement");
            }
            float neutral[3];std::copy(VR().m_firstPersonNeutral,VR().m_firstPersonNeutral+3,neutral);
            PHD_3DPOS repeat{};Anchor(repeat);
            Check(!std::memcmp(neutral,VR().m_firstPersonNeutral,sizeof(neutral)),"stereo repeat cannot consume the grip offset twice");
            Check(VR().m_firstPersonNeutral[1]==neutralHeight && VR().HeadYawRadians()==yaw,
                  "grip centering preserves calibrated height and head orientation");
        }
        Check(itemBefore==std::string(reinterpret_cast<char*>(itemMemory),sizeof(itemMemory)),"centering the view cannot move native hand contacts or Lara's collision root");
        const float before=VR().m_firstPersonNeutral[0];
        state=2;clock.Advance(1./hz);++VR().m_poseSerial;Anchor(camera);
        Check(!g_gripEye.active && VR().m_firstPersonNeutral[0]==before,"leaving a grip stops correction without resetting tracking again");
    }
    VR().m_system=nullptr;
    std::printf("PASS: %d production hanging-eye alignment checks (TR4/5)\n",checks);
}
