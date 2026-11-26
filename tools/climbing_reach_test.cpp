// Exercise production palettes: camera retreat must not move climbing contacts.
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
    float fixture[33*12]{},palette[33*12]{},repeat[33*12]{},poses[33*12]{};
    int32_t mapping[33]{};Frame bind[15]{};skinFixture=fixture;
    bool limitedLadder=false,movedLadder=false,solvedLedge=false;
    trackingtest::Clock clock;
    for(int count:{15,33}) for(int which:{0,1}) for(bool fullBody:{false,true})
    for(bool straight:{false,true}) for(float yaw:{-1.9f,0.f,.8f})
    for(int state:{10,19,30,31,54,55,75,76,77,78,79,82,83,139,56,57,58,59,60,61})
    for(float retreat:{0.f,48.f,512.f}) {
        const bool ladder=locomotion::IsLadderState(state);
        const Basis rotation=RotationMatrix(AxisRotation({0,1,0},yaw));
        Vec positions[15]={{0,-900,0},{-100,-900,0},{-100,-450,0},{-100,0,0},
            {100,-900,0},{100,-450,0},{100,0,0},{0,-1200,0},
            {180,-1250,0},{180,-1375,125},{180,-1500,250},
            {-180,-1250,0},{-180,-1375,125},{-180,-1500,250},{0,-1500,0}};
        if(!straight) {positions[9].x+=70;positions[12].x-=110;}
        for(int j=0;j<15;++j) {
            bind[j]={rotation,Transform(rotation,positions[j])};bodyJointWorld[j]=bind[j].origin;
            Frame inverse{};Check(Inverse(bind[j],inverse),"native climbing bind invertible");
            auto* m=reinterpret_cast<float*>(object+1676)+j*16;
            for(int r=0;r<3;++r) for(int c=0;c<3;++c) m[c*4+r]=inverse.basis.r[r][c];
            m[12]=inverse.origin.x;m[13]=inverse.origin.y;m[14]=inverse.origin.z;m[15]=1;
        }
        skinFixtureCount=count;auto* geom=object+off::object_geom;
        *reinterpret_cast<int32_t*>(geom+28)=count==15 ? 0 : count;
        *reinterpret_cast<int32_t**>(geom+48)=mapping;*reinterpret_cast<float**>(geom+72)=poses;
        // A nonzero render-camera origin catches accidental world/palette mixing.
        const Vec camera{73,-1100,-91};
        for(int i=0;i<count;++i) {
            const int joint=count==15 ? i : (i*7)%15;mapping[i]=joint;
            Frame inverse{};Inverse(bind[joint],inverse);auto raw=inverse;
            for(int r=0;r<3;++r) {raw.basis.r[r][1]=inverse.basis.r[r][2];raw.basis.r[r][2]=-inverse.basis.r[r][1];}
            WriteRows(raw,poses+i*12);WriteRows({IdentityBasis(),Scale(camera,-1)},fixture+i*12);
        }
        config=Config{};config.enabled=config.firstPerson=config.firstPersonMotionGuns=true;
        config.firstPersonFullBodyIK=fullBody;config.firstPersonUnarmedIK=true;
        config.firstPersonBodyForwardCm=0;config.firstPersonAnchorX=config.firstPersonAnchorY=0;
        config.firstPersonAnchorZ=config.firstPersonInteractionAnchorZ=0;
        config.positionalTracking=config.firstPersonHeadTranslation=true;
        game=dll.game=which;std::memset(itemMemory,0,sizeof(itemMemory));std::memset(laraMemory,0,sizeof(laraMemory));
        *reinterpret_cast<int16_t*>(itemMemory+off::item_hit_points)=1000;
        *reinterpret_cast<int16_t*>(itemMemory+off::item_anim_state)=int16_t(state);
        *reinterpret_cast<int16_t*>(itemMemory+off::item_goal_state)=int16_t(state);
        reinterpret_cast<PHD_3DPOS*>(itemMemory+off::item_pos)->y_rot=int16_t(yaw*32768/3.14159265f);
        *reinterpret_cast<int16_t*>(laraMemory+off::lara_vehicle)=which==0 ? -1 : 0;
        *reinterpret_cast<int16_t*>(laraMemory+2)=1;*reinterpret_cast<int16_t*>(laraMemory+4)=1;
        *reinterpret_cast<uint32_t*>(itemMemory+off::item_mesh_bits)=0x3fff;
        appMemory[0x9e4]=1;water=0;cutseq=cutseqNumber=cutseqTransition=spotCamera=0;
        g_active=g_runtimeEnabled=g_haveHeading=g_scenePoseValid=true;g_headingItem=itemMemory;g_headingBase=yaw;
        g_haveManualInput=false;g_groundEye.Reset();ResetBodyFollower();g_autoBodyCalibration.pending=false;
        g_bodyVisualOffset=g_bodyWallOffset={};
        g_ladderTorsoOffset=ladder ? locomotion::Rotate({0,-64},yaw) : locomotion::Vec{};
        const auto wall=locomotion::Rotate({0,-retreat},yaw);
        g_scenePose={int32_t(wall.x),-1500,int32_t(wall.z)};
        ApplyBodyWallClearance(itemMemory,wall);
        Check(g_bodyWallOffset.x==0 && g_bodyWallOffset.z==0,"camera retreat cannot translate climbing contact palette");
        g_bodySkinScope=true;g_renderArm=-1;g_pistolBodyScope=false;g_shadowDll=nullptr;fraction=256;
        worldCameraValid=true;worldCameraPos[0]=camera.x;worldCameraPos[1]=camera.y;worldCameraPos[2]=camera.z;
        VR().m_system=reinterpret_cast<vr::IVRSystem*>(uintptr_t(1));VR().m_poseValid=true;Head(.4f);
        VR().RecenterFirstPersonHead();testCalibration={};
        for(int hand=0;hand<2;++hand) {VR().m_controllerPoseValid[hand]=true;VR().m_rawControllerPose[hand]=VR().m_rawHeadPose;}
        clock.Advance(1./90.);++VR().m_poseSerial;
        const auto scene=g_scenePose;const auto itemBefore=std::string(reinterpret_cast<char*>(itemMemory),sizeof(itemMemory));
        if(fullBody && !ladder) Check(FullBodyIKReady(),"ledge fixture enters full-body IK");
        Check(Detour_GetJoints(itemMemory,palette,0)==count,"climbing render retains palette size");
        Frame posed[15]{};
        for(int i=0;i<count;++i) {posed[mapping[i]]=Multiply(ReadRows(palette+i*12),bind[mapping[i]]);posed[mapping[i]].origin=Add(posed[mapping[i]].origin,camera);}
        Frame inverseChest{};Inverse(bind[7],inverseChest);
        for(int first:{8,11}) {
            Check(Length(Sub(posed[first+2].origin,bind[first+2].origin))<.03f,"climbing wrist stays on native world contact after camera retreat");
            for(int r=0;r<3;++r) for(int c=0;c<3;++c)
                Check(std::fabs(posed[first+2].basis.r[r][c]-bind[first+2].basis.r[r][c])<.003f,"climbing wrist retains native orientation and size");
            Check(Length(Sub(posed[first].origin,Transform(Multiply(posed[7],inverseChest),bind[first].origin)))<.03f,"both shoulders follow chest sockets");
            for(int j=0;j<2;++j) {
                const float before=Length(Sub(bind[first+j+1].origin,bind[first+j].origin));
                if(std::fabs(Length(Sub(posed[first+j+1].origin,posed[first+j].origin))-before)>=.03f)
                    std::fprintf(stderr,"length: count=%d game=%d IK=%d straight=%d yaw=%.2f state=%d retreat=%.0f arm=%d segment=%d before=%.4f after=%.4f\n",
                        count,which,fullBody,straight,yaw,state,retreat,first,j,before,Length(Sub(posed[first+j+1].origin,posed[first+j].origin)));
                Check(std::fabs(Length(Sub(posed[first+j+1].origin,posed[first+j].origin))-before)<.03f,"climbing cannot stretch either arm segment");
            }
        }
        if(ladder) {
            const float travel=Length(Sub(posed[7].origin,bind[7].origin));
            limitedLadder|=travel<retreat+63;movedLadder|=travel>1;
            for(int j=0;j<7;++j) Check(Length(Sub(posed[j].origin,bind[j].origin))<.03f,"ladder pelvis and feet remain authored");
        } else if(fullBody) solvedLedge|=Length(Sub(posed[7].origin,bind[7].origin))>1;
        else Check(!std::memcmp(palette,fixture,count*12*sizeof(float)),"without body IK ledge animation stays entirely native");
        Detour_GetJoints(itemMemory,repeat,0);
        for(int i=0;i<count*12;++i) Check(std::fabs(palette[i]-repeat[i])<.003f,"stereo repeat cannot accumulate climbing correction");
        Check(!std::memcmp(&scene,&g_scenePose,sizeof(scene)) && itemBefore==std::string(reinterpret_cast<char*>(itemMemory),sizeof(itemMemory)),"render correction leaves camera and native gameplay state unchanged");
        g_active=false;Detour_GetJoints(itemMemory,repeat,0);
        Check(!std::memcmp(repeat,fixture,count*12*sizeof(float)),"third person retains native climbing skeleton");
    }
    Check(limitedLadder && movedLadder && solvedLedge,"coverage includes limited and allowed clearance plus active ledge IK");
    VR().m_system=nullptr;
    std::printf("PASS: %d climbing contact checks (TR4/5, ladders/ledges, IK on/off)\n",checks);
}
