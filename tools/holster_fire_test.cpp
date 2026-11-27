#define main UnusedFullFirstPersonSuite
#include "first_person_tests.cpp"
#undef main
namespace tr { void VRMenuShutdown() {} }
int main() {
    using namespace tr;
    TestHolsterGestures();
    TestHolsterHoverHaptics();
    g_boundBase=reinterpret_cast<uint64_t>(GetModuleHandleW(nullptr));
    const auto rva=[](const void* p){return uint32_t(reinterpret_cast<uint64_t>(p)-g_boundBase);};
    dll.lara=rva(laraMemory);dll.laraItem=rva(&laraItem);dll.camera=rva(cameraMemory);
    dll.input=rva(&actionInput);dll.frameFrac=rva(&fraction);
    dll.getJointAbsPositionLerp=rva(reinterpret_cast<void*>(&FakeHandJoint));g_boundDll=&dll;
    MotionDll motion{};motion.app=rva(&motionApp);g_motionDll=&motion;
    g_hFireWeapon.m_trampoline=reinterpret_cast<void*>(&FakeFire);
    for(int which:{0,1}) for(int style:{0,1}) for(int weapon:{1,2,3,4,5,6}) for(int hand:{0,1}) {
        if(hand==0 && !motiongun::DualWeapon(weapon)) continue;
        config=Config{};config.firstPerson=config.enabled=true;
        config.firstPersonFullBodyIK=false;
        config.positionalTracking=config.firstPersonHeadTranslation=config.firstPersonMotionGuns=true;
        game=dll.game=which;g_active=g_runtimeEnabled=g_haveHeading=g_scenePoseValid=true;
        g_motionHooksReady=g_longGunHooksReady=true;g_headingItem=itemMemory;g_headingBase=0;
        std::memset(itemMemory,0,sizeof(itemMemory));std::memset(laraMemory,0,sizeof(laraMemory));
        std::memset(cameraMemory,0,sizeof(cameraMemory));std::memset(appMemory,0,sizeof(appMemory));
        *reinterpret_cast<int16_t*>(itemMemory+off::item_anim_state)=2;
        *reinterpret_cast<int16_t*>(itemMemory+off::item_hit_points)=1000;
        *reinterpret_cast<int16_t*>(laraMemory+off::lara_vehicle)=which==0?-1:0;
        auto& status=*reinterpret_cast<int16_t*>(laraMemory+2);
        *reinterpret_cast<int16_t*>(laraMemory+4)=int16_t(weapon);
        appMemory[0x9e4]=1;appMemory[0x9ec]=uint8_t(style);water=0;
        VR().m_system=reinterpret_cast<vr::IVRSystem*>(1);VR().m_poseValid=true;
        Head(0);VR().RecenterFirstPersonHead();
        VR().m_controllerPoseValid[0]=VR().m_controllerPoseValid[1]=true;
        for(auto& pose:VR().m_rawControllerPose)pose=VR().m_rawHeadPose;
        ResetPhysicalHolsters();g_gunEquip.Reset();g_gunTriggers.Reset();g_triggerWeapon=0;
        const int slot=motiongun::DualWeapon(weapon)?hand:2;
        g_holsters.Poll(hand,true,true,slot,weapon,.02f,0,weapon);
        g_holsters.Poll(hand,true,true,slot,weapon,.40f,0,weapon);
        uint8_t lt=0,rt=0;UpdateGunTriggers(lt,rt,true,100);
        Check(lt==255 && !g_gunTriggers.WantsShot(),"grip withdrawal requests native draw without firing");
        status=2;lt=rt=0;UpdateGunTriggers(lt,rt,true,110);
        status=4;lt=rt=0;UpdateGunTriggers(lt,rt,true,120);
        Check(MotionReady() && g_holsters.hand[hand].claimed,"weapon is ready while original drawing grip remains held");
        const int16_t aim[2]={};
        for(int n=0;n<4;++n) {
            Check(g_holsters.Poll(hand,true,true,slot,weapon,.40f,4,weapon),"grip stays owned during firing");
            lt=hand==0?255:0;rt=hand==1?255:0;UpdateGunTriggers(lt,rt,true,130+n);
            Check(g_gunTriggers.pending[hand] && !g_gunTriggers.pending[1-hand],"LT/LG and RT/RG queue only the drawn hand");
            const int before=nativeShotCalls;
            if(weapon<=3) Check(FireWeaponForHand(hand,weapon,nullptr,nullptr,aim)==-1,"handgun native guard accepts fire with grip held");
            else RunLongShot(weapon,weapon==6,[&](const LongShot* shot) {
                Check(shot!=nullptr,"long weapon enters its tracked firing operation with grip held");
                FireWeaponForHand(1,weapon,nullptr,nullptr,aim);
            });
            Check(nativeShotCalls==before+1 && nativeShotHand==hand,"native shot uses the requested tracked hand");
        }
        g_holsters.Poll(hand,true,true,slot,weapon,.02f,4,weapon);
        lt=hand==0?255:0;rt=hand==1?255:0;UpdateGunTriggers(lt,rt,true,200);
        Check(!g_gunTriggers.WantsShot(),"returning to holster suppresses fire");
        g_gunTriggers.pending[hand]=true;
        const int before=nativeShotCalls;
        Check(FireWeaponForHand(hand,weapon,nullptr,nullptr,aim)==0 && nativeShotCalls==before,"native guard rejects stale shot during transfer");
        if(weapon>3) RunLongShot(weapon,false,[](const LongShot*){Check(false,"long operation cannot fire during transfer");});
        g_holsters.Poll(hand,false,true,slot,weapon,.02f,4,weapon);
        Check(!g_holsters.Has(hand),"grip release inside holster still stows gun");
    }
    TestPhysicalHolsters(rva);
    VR().m_system=nullptr;
    std::printf("PASS: %d holster and held-grip firing checks (TR4/5, both hands, all weapons)\n",checks);
}
