#define main UnusedFullFirstPersonSuite
#include "first_person_tests.cpp"
#undef main
namespace tr { void VRMenuShutdown() {} }
namespace {
float faceX=0,faceZ=1,faceDistance=200;
int faceKind=0;
void __cdecl CrateFace(tr::RoomCollision* c,int32_t x,int32_t y,int32_t z,int16_t,int32_t height) {
    for(int i=0;i<18;i+=3) {
        c->floorSamples[i]=-y;c->floorSamples[i+1]=-4096-y+height;
    }
    if(x*faceX+z*faceZ+c->radius>=faceDistance) {
        if(faceKind==0) c->floorSamples[3]=-768-y;
        else if(faceKind==1) c->hitStatic=1;
        else {c->type=8;c->shift[0]=c->old[0]-x;c->shift[2]=c->old[2]-z;}
    }
}
}
int main() {
    using namespace tr;
    g_boundBase=reinterpret_cast<uint64_t>(GetModuleHandleW(nullptr));
    const auto rva=[](const void* p){return uint32_t(reinterpret_cast<uint64_t>(p)-g_boundBase);};
    dll.lara=rva(laraMemory);dll.laraItem=rva(&laraItem);dll.camera=rva(cameraMemory);
    dll.frameFrac=rva(&fraction);dll.getCollisionInfo=rva(reinterpret_cast<void*>(&CrateFace));
    g_boundDll=&dll;
    auto& state=*reinterpret_cast<int16_t*>(itemMemory+off::item_anim_state);
    for(int which:{0,1}) for(float heading:{0.f,.8f,-1.9f,3.14159265f})
    for(int face=0;face<8;++face) for(int kind:{0,1,2}) for(float carry:{.14805f,.35f})
    for(int nativeState:{0,1,2,3,9,12,15,25,26,27,28,29,71,80}) {
        config=Config{};config.enabled=config.firstPerson=config.firstPersonFullBodyIK=true;
        config.firstPersonWallCollision=false;config.firstPersonMovementStabilization=true;
        config.positionalTracking=config.firstPersonHeadTranslation=true;
        config.firstPersonBodyForwardCm=0;
        std::memset(itemMemory,0,sizeof(itemMemory));std::memset(laraMemory,0,sizeof(laraMemory));
        *reinterpret_cast<int16_t*>(itemMemory+off::item_hit_points)=1000;
        *reinterpret_cast<int16_t*>(laraMemory+off::lara_vehicle)=which==0?-1:0;
        game=dll.game=which;water=0;fraction=256;state=int16_t(nativeState);
        g_active=g_haveHeading=g_scenePoseValid=true;g_headingItem=itemMemory;g_headingBase=heading;
        g_haveManualInput=false;g_shifted=false;ResetBodyFollower();
        VR().m_system=reinterpret_cast<vr::IVRSystem*>(uintptr_t(1));VR().m_poseValid=true;
        Head(0);VR().RecenterFirstPersonHead();
        const float angle=face*3.14159265359f/4;
        faceX=std::sin(angle);faceZ=std::cos(angle);faceKind=kind;
        const auto local=locomotion::Rotate({faceX,faceZ},-heading);
        VR().m_rawHeadPose.m[0][3]+=local.x*carry;VR().m_rawHeadPose.m[2][3]-=local.z*carry;
        for(int hand=0;hand<2;++hand) {
            VR().m_controllerPoseValid[hand]=true;VR().m_rawControllerPose[hand]=VR().m_rawHeadPose;
            VR().m_rawControllerPose[hand].m[0][3]+=hand?.2f:-.2f;
            VR().m_rawControllerPose[hand].m[1][3]-=.6f;
        }
        trackingtest::Clock clock;++VR().m_poseSerial;UpdateControllerBodyAnchor();
        const auto rawHead=VR().m_rawHeadPose;
        float neutral[3];std::copy(VR().m_firstPersonNeutral,VR().m_firstPersonNeutral+3,neutral);
        const auto itemBefore=std::string(reinterpret_cast<char*>(itemMemory),sizeof(itemMemory));
        for(int frame=0;frame<75;++frame) {
            clock.Advance(1./90);++VR().m_poseSerial;
            // First reproduce carried tracking under stick travel, then lean
            // with planted hands after stopping. Only the second stays free.
            g_haveManualInput=frame<20;g_manualLocal={0,1};
            const float lean=std::max(0,frame-30)*.004f;
            VR().m_rawHeadPose=rawHead;
            VR().m_rawHeadPose.m[0][3]+=local.x*lean;
            VR().m_rawHeadPose.m[2][3]-=local.z*lean;
            PHD_3DPOS eye{int32_t(std::lround(faceX*140)),-700,int32_t(std::lround(faceZ*140))};
            ClampRenderedHeadToCollision(itemMemory,eye);
            locomotion::Vec view{};VR().FirstPersonViewOffset(view.x,view.z);
            const auto world=locomotion::Rotate(view,heading)*LiveWorldUnitsPerMetre();
            const float depth=(eye.x_pos+world.x)*faceX+(eye.z_pos+world.z)*faceZ;
            Check(depth-lean*LiveWorldUnitsPerMetre()<faceDistance-firstperson::EyeWallRadius+2,
                "retained body displacement cannot bypass any crate face during stick movement or after stopping");
            if(frame>30) Check(depth>faceDistance-firstperson::EyeWallRadius-3+lean*LiveWorldUnitsPerMetre(),
                "deliberate head-only leaning remains free after body clearance");
            const auto first=eye;
            PHD_3DPOS repeat{int32_t(std::lround(faceX*140)),-700,int32_t(std::lround(faceZ*140))};
            ClampRenderedHeadToCollision(itemMemory,repeat);
            Check(!std::memcmp(&first,&repeat,sizeof(first)),"stereo repeats give identical collision correction");
            Check(eye.y_pos==-700 && !std::memcmp(neutral,VR().m_firstPersonNeutral,sizeof(neutral)),
                "horizontal protection preserves camera height and tracking calibration");
            Check(itemBefore==std::string(reinterpret_cast<char*>(itemMemory),sizeof(itemMemory)),
                "camera protection never changes Lara's native collision root or animation");
        }
    }
    VR().m_system=nullptr;
    std::printf("PASS: %d retained-tracking crate-face checks (TR4/5, four faces and diagonals)\n",checks);
}
