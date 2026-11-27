// Exercise the production tracking-to-render placement path after a held lean.
#define main UnusedFullFirstPersonSuite
#include "first_person_tests.cpp"
#undef main
namespace tr { void VRMenuShutdown() {} }
int main() {
    using namespace tr;using namespace tr::motiongun;using namespace tr::firstperson;
    g_boundBase=reinterpret_cast<uint64_t>(GetModuleHandleW(nullptr));
    const auto rva=[](const void* p){return uint32_t(reinterpret_cast<uint64_t>(p)-g_boundBase);};
    dll.lara=rva(laraMemory);dll.laraItem=rva(&laraItem);g_boundDll=&dll;
    config=Config{};config.enabled=config.firstPerson=config.firstPersonFullBodyIK=true;
    config.firstPersonMovementStabilization=true;config.firstPersonBodyForwardCm=10;
    VR().m_system=reinterpret_cast<vr::IVRSystem*>(uintptr_t(1));VR().m_poseValid=true;
    for(int which:{0,1}) for(int hz:{60,90,120}) for(float direction:{-1.f,1.f}) {
        game=dll.game=which;water=0;
        std::memset(itemMemory,0,sizeof(itemMemory));std::memset(laraMemory,0,sizeof(laraMemory));
        *reinterpret_cast<int16_t*>(itemMemory+off::item_hit_points)=1000;
        *reinterpret_cast<int16_t*>(itemMemory+off::item_anim_state)=2;
        *reinterpret_cast<int16_t*>(laraMemory+off::lara_vehicle)=which==0 ? -1 : 0;
        g_active=g_haveHeading=g_scenePoseValid=true;g_headingItem=itemMemory;g_headingBase=0;
        g_haveManualInput=false;ResetBodyFollower();g_renderTurn.Reset();g_shadowDll=nullptr;
        g_groundEye.valid=true;g_groundEye.local={30,-700,110};g_groundEye.bodyLocal={0,110};
        Head(0);VR().RecenterFirstPersonHead();
        for(int hand=0;hand<2;++hand) {
            auto& pose=VR().m_rawControllerPose[hand];pose=VR().m_rawHeadPose;
            pose.m[0][3]+=hand ? .2f : -.2f;pose.m[1][3]-=.6f;pose.m[2][3]-=.35f;
            VR().m_controllerPoseValid[hand]=true;
        }
        trackingtest::Clock clock;
        // Head-only translation creates a retained body correction. This was
        // the missing case when testing turns from a fresh, centered neutral.
        for(int i=0;i<=hz;++i) {
            clock.Advance(1./hz);++VR().m_poseSerial;
            VR().m_rawHeadPose.m[0][3]=1+.12f*i/hz;
            VR().m_rawHeadPose.m[2][3]=-2-.07f*i/hz;
            UpdateControllerBodyAnchor();
        }
        Check(Length(g_controllerBodyAnchor.visualOffset)>.1f,"fixture retains a real head-only lean before stick turning");
        const auto itemBefore=std::string(reinterpret_cast<char*>(itemMemory),sizeof(itemMemory));
        const float units=LiveWorldUnitsPerMetre();
        const Vec camera{17,25,31},pelvis{40,-400,60};
        Vec initialRelative{},lastWorld{},lastEye{};
        for(int i=0;i<=hz*19;++i) {
            // Three revolutions plus 30 degrees, then hold the partial turn.
            const float rate=i>0 && i<=hz*18+hz/2 ? direction*kPi/3 : 0;
            g_renderTurn.Sample(rate,TurnTime());
            clock.Advance(1./hz);++VR().m_poseSerial;AdvanceStickTurn(TurnTime());
            const auto scene=locomotion::Rotate({g_groundEye.local.x,g_groundEye.local.z},g_headingBase);
            g_scenePose={int32_t(std::lround(scene.x)), -700, int32_t(std::lround(scene.z))};
            // Native/follower heading carries the artificial turn with no
            // physical yaw. Use the production placement and configured offset.
            g_bodyFollower.valid=true;g_bodyFollower.yaw=g_bodyFollower.base=g_headingBase;g_bodyFollower.time=TurnTime();
            const auto place=[&]() {
                const auto mesh=BodyMeshOffset(itemMemory);
                return Add(Add(pelvis,camera),Add(FixedBodyPlacement(itemMemory,pelvis,camera),{mesh.x,0,mesh.z}));
            };
            const Vec world=place();
            locomotion::Vec view{};VR().FirstPersonViewOffset(view.x,view.z);
            view=locomotion::Rotate(view,g_headingBase)*units;
            const Vec eye{g_scenePose.x_pos+view.x,0,g_scenePose.z_pos+view.z};
            const Vec relative=YawVector(Flat(Sub(world,eye)),-g_headingBase);
            if(i==0) initialRelative=relative;
            Check(Length(Sub(relative,initialRelative))<.05f,"production mesh remains aligned with the camera through every partial and full stick turn");
            if(i>0) Check(Length(Sub(eye,lastEye))<.05f,"stick rotation keeps the rendered eye fixed instead of orbiting Lara's root");
            Check(Length(Sub(world,place()))<.001f,"second stereo draw cannot move the body again");
            if(i>hz*18+hz/2+1) {
                Check(Length(Sub(world,lastWorld))<.001f && Length(Sub(eye,lastEye))<.001f,
                      "releasing the stick at a partial turn leaves camera and mesh stationary");
            }
            lastWorld=world;lastEye=eye;
        }
        Check(itemBefore==std::string(reinterpret_cast<char*>(itemMemory),sizeof(itemMemory)),
              "render correction leaves native collision and animation state unchanged");
    }
    VR().m_system=nullptr;
    std::printf("PASS: %d production stick-turn centering checks (TR4/5)\n",checks);
}
