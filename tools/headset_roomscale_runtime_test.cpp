#define main UnusedFullFirstPersonSuite
#include "first_person_tests.cpp"
#undef main
namespace tr { void VRMenuShutdown() {} }
int main() {
    using namespace tr;
    g_boundBase=reinterpret_cast<uint64_t>(GetModuleHandleW(nullptr));
    const auto rva=[](const void* p){return uint32_t(reinterpret_cast<uint64_t>(p)-g_boundBase);};
    dll.lara=rva(laraMemory);dll.laraItem=rva(&laraItem);dll.camera=rva(cameraMemory);
    dll.input=rva(&actionInput);dll.analogInput=rva(analogMemory);dll.frameFrac=rva(&fraction);
    dll.getCollisionInfo=rva(reinterpret_cast<void*>(&FakeCollision));
    dll.getFloor=rva(reinterpret_cast<void*>(&FakeFloor));dll.getHeight=rva(reinterpret_cast<void*>(&FakeHeight));
    dll.itemNewRoom=rva(reinterpret_cast<void*>(&FakeNewRoom));
    dll.playingCutseq=rva(&cutseq);dll.cutseqNum=rva(&cutseqNumber);
    dll.cutseqTrigger=rva(&cutseqTransition);dll.useSpotCam=rva(&spotCamera);g_boundDll=&dll;
    VR().m_system=reinterpret_cast<vr::IVRSystem*>(uintptr_t(1));VR().m_poseValid=true;
    trackingtest::Clock clock;
    for(int which:{0,1})for(bool full:{false,true})for(int hz:{60,90,120})for(int direction:{-1,1})for(bool blocked:{false,true})
    for(bool turning:{false,true})for(bool walking:{false,true})for(bool lateral:{false,true}) {
        config=Config{};config.enabled=config.firstPerson=true;
        config.firstPersonRoomscaleMove=config.positionalTracking=config.firstPersonHeadTranslation=true;
        config.firstPersonMovementStabilization=true;config.firstPersonFullBodyIK=full;
        config.firstPersonRoomscaleDeadzoneMetres=.02f;
        game=dll.game=which;std::memset(itemMemory,0,sizeof(itemMemory));std::memset(laraMemory,0,sizeof(laraMemory));
        *reinterpret_cast<int16_t*>(itemMemory+off::item_hit_points)=1000;
        *reinterpret_cast<int16_t*>(itemMemory+off::item_anim_state)=*reinterpret_cast<int16_t*>(itemMemory+off::item_goal_state)=2;
        *reinterpret_cast<int16_t*>(laraMemory+off::lara_vehicle)=which==0?-1:0;
        water=cutseq=cutseqNumber=cutseqTransition=spotCamera=0;appMemory[0x9e4]=1;
        g_active=g_runtimeEnabled=g_haveHeading=true;g_headingItem=itemMemory;g_headingBase=0;
        g_haveManualInput=g_shifted=false;g_dragCurrent=g_dragShown=g_dragPrevious={};
        g_roomscaleFollower={};g_roomscaleFollowTime={};ResetControllerBodyAnchor();
        collisionMode=blocked?1:0;collisionCalls=0;
        const auto tracking=[&](float turn,float pitch,float travel) {
            Head(turn,pitch);auto& p=VR().m_rawHeadPose;
            p.m[0][3]+=-.15f*p.m[0][2]+.08f*p.m[0][1]+(lateral?travel:0);
            p.m[2][3]+=-.15f*p.m[2][2]+.08f*p.m[2][1]-(lateral?0:travel);
            VR().m_headFromTracking=InvertRigid(FromHmd(p));
        };
        tracking(0,0,0);VR().RecenterFirstPersonHead();
        VR().m_controllerPoseValid[0]=VR().m_controllerPoseValid[1]=false;
        auto& pos=*reinterpret_cast<PHD_3DPOS*>(itemMemory+off::item_pos);
        const float scale=LiveWorldUnitsPerMetre();
        for(int n=0;n<hz*2;++n) {
            // Move for half a second, then stop: queued displacement must still
            // drain, even with both controllers untracked and no fresh delta.
            const float t=n/float(hz);
            tracking(turning?t*6.2831853f:0,turning?-.9f*std::sin(t*2):0,
                walking?direction*.4f*std::min(1.f,n/(hz*.5f)):0);
            clock.Advance(1./hz);++VR().m_poseSerial;
            const auto accepted=DragBody(itemMemory);
            // Emulate the render consumer at fraction 1, exactly once.
            VR().ConsumeHeadFloorOffset(accepted.x,accepted.z);g_dragShown=g_dragCurrent;
            Check(pos.y_pos==0,"roomscale sweep cannot alter height");
        }
        if(walking)Check(collisionCalls>0,"physical displacement reaches native collision without controllers or IK");
        else Check(collisionCalls==0,"neck rotation and looking down never request a collision-root step");
        if(blocked)Check(pos.x_pos==0 && pos.z_pos==0,"wall blocks headset roomscale movement");
        else Check(std::fabs((lateral?pos.x_pos:pos.z_pos)/scale-(walking?direction*.4f:0))<.025f,"stationary tail drains movement once to positional deadzone");
        float residualX,residualZ;BodyTrackingOffset(residualX,residualZ,true);
        Check(std::fabs(pos.x_pos/scale+residualX-(walking&&lateral?direction*.4f:0))<.001f &&
              std::fabs(pos.z_pos/scale+residualZ-(walking&&!lateral?direction*.4f:0))<.001f,
              "collision root plus pivot residual equals translation once while turning");
    }
    VR().m_system=nullptr;
    std::printf("PASS: %d actual roomscale collision/consumption checks (TR4/5, IK on/off, missing controllers, 60/90/120 Hz)\n",checks);
}
