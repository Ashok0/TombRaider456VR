#include "HeadAudio.h"
#include "HKScopeMath.h"
#include "GameDll.h"
#include "Config.h"
#include "Engine.h"
#include "VRSystem.h"
#include "InlineHook.h"
#include "Log.h"
#include "FirstPerson.h"
#include <windows.h>
#include <cmath>
#include <cstring>

// Head-relative sound panning, and the gunshot volume boost.
//
// TR4 and TR5 pan and attenuate every positional sound from the camera, in two
// places that read the camera from two different globals:
//
//   SoundEffect(sfx, PHD_3DPOS* pos, flags)     -- when a sound starts
//       d   = pos - phd_Viewer.pos              (range cull, volume)
//       pan = atan2(d.x, d.z) + CamYRot
//   GetPanVolume(SoundSlot*)                    -- every frame, for each
//       d   = slot.pos - camera.pos             -- sound still playing
//       pan = atan2(d.x, d.z) + CamYRot
//
// CamYRot is minus the camera's yaw (phd_LookAt: mGetAngle(cam, target)), so
// pan is the sound's bearing relative to the view, exactly as in TR1-3.
// Neither global knows about the headset, so turning your head never moves a
// sound, and in first person the "microphone" is wherever the game camera is.
//
// For the duration of each of those two calls this writes the head's world
// position and facing into the globals that call reads, then puts the game's
// values back. The only other readers of CamYRot (two TR5 visual effects) are
// never called from inside them (tools\verify_head_audio.py), and the head
// pose is the one the stereo views use: HeadView * the game's w2v.

namespace tr {
namespace headaudio {

struct Build { uint32_t stamp,soundEffect,getPanVolume,phdViewer,camYRot,playSample,playSampleLooped,laSlot,updateMike,stopSoundEffect; };
// PDB rows by name; retail rows from tools\port_addresses.py, all four checked
// by tools\verify_head_audio.py.
constexpr Build builds[]={
    {0x696B4999,0xD38E0,0xD40E0,0x4947A0,0x494884,0xA4860,0xA48D0,0x1F7280,0xE5580,0xD42E0}, // TR4 PDB
    {0x696B499C,0xA40A0,0xA48A0,0x4EF8A0,0x4EF98C,0x9DBC0,0x9DC30,0x1B81B0,0xD9B00,0xA4AA0}, // TR5 PDB
    {0x68C12FDA,0xD43F0,0xD4C10,0x4956E0,0x4957C4,0xA5400,0xA5470,0x1F81C0,0xE60A0,0xD4E10}, // TR4 retail
    {0x68C12FE9,0xA43C0,0xA4BE0,0x4EF7E0,0x4EF8CC,0x9DF30,0x9DFA0,0x1B80F0,0xD9D90,0xA4DE0}, // TR5 retail
};
// Identical in all four DLLs.
constexpr uint8_t kSoundEffectPrologue[]={0x48,0x89,0x5c,0x24,0x20}; // mov [rsp+20h],rbx
constexpr uint8_t kPanVolumePrologue[]={0x40,0x53,0x48,0x83,0xec,0x30}; // push rbx; sub rsp,30h
constexpr uint8_t kPlaySamplePrologue[]={0x48,0x89,0x5c,0x24,0x08}; // mov [rsp+8],rbx (both variants)
constexpr uint32_t kItemPos=96; // ITEM_INFO::pos (PHD_3DPOS, 20 bytes)
constexpr uint32_t kItemRoom=28; // ITEM_INFO::room_number
// camera.pos is a GAME_VECTOR: room_number int16 at +12.
constexpr uint32_t kCameraRoom=12;
// UpdateMike (identical prologue in all four DLLs): mov [rsp+8],rbx.
constexpr uint8_t kUpdateMikePrologue[]={0x48,0x89,0x5c,0x24,0x08};
// LaSlot: 48 SoundSlots of 36 bytes; nVolume at +4.
constexpr int kSlots=48;constexpr uint32_t kSlotSize=36,kSlotVolume=4,kSlotSampleInfo=16;
// APP::sampleStop(voice) in the shared tomb456.exe host (same call offset in
// all four DLLs). Voice index == LaSlot index.
constexpr uint32_t kAppSampleStop=0x3D0;
using Fn_SampleStop=void (__cdecl*)(int32_t);

hook::InlineHook g_soundHook,g_panHook,g_playHook,g_playLoopHook,g_mikeHook,g_stopHook;
const GameDllLayout* g_dll=nullptr;
const Build* g_build=nullptr;
uint64_t g_base=0,g_failedBase=0;
struct Listener { bool valid=false;int32_t x=0,y=0,z=0;int16_t angle=0;uint64_t tick=0;int16_t room=-1; } g_listener;
int g_loggedRooms=0;
int g_logged=0,g_loggedShots=0,g_loggedBoosts=0;uint64_t g_nextLog=0;
// The tracked muzzle of the last shot that really fired. Every sound of
// Lara's played within kShotWindowMs of it -- TR4 plays two per shot -- is
// that shot's (see LaraSoundSource and the boost below).
struct Shot { bool valid=false;int32_t x=0,y=0,z=0;double ms=0; } g_shot;
constexpr double kShotWindowMs=30;

// GunshotVolume. The TR4-6 mixer (tomb456.exe) maps volume through
// 1 - sqrt(1 - v^2), so anything below full is cut hard, and a gunshot at the
// game's own level is much quieter than in TR1-3. A shot's volume is raised
// when it starts (S_SoundPlaySample) and again every frame after, because
// SoundEffects recomputes each playing slot's volume from its unboosted
// OrigVolume (GetPanVolume). Capped at the engine's 0x7FFF.
int g_boostPercent=0;          // non-zero only inside a gunshot's SoundEffect
bool g_shotSound=false;        // inside one of Lara's gunshot SoundEffects
int g_loggedSteals=0;
bool g_boosted[kSlots]{};      // slot started by a boosted gunshot
// Some guns play their shot sound just BEFORE FireWeapon reports the shot.
// Lara's recent sound starts are kept, so a shot can claim (boost) a sound
// that started a moment earlier, and the sound IDs found that way twice are
// learned as gunshots and boosted from their first moment after that.
struct Recent { int32_t slot=-1;int64_t sfx=0;double ms=-1e9; };
Recent g_recent[8];int g_recentNext=0;
bool g_inLaraSound=false;int64_t g_currentSfx=0;
struct Learned { int64_t sfx;int hits; };
Learned g_learned[16];int g_learnedCount=0;
int64_t g_slotSfx[kSlots];     // sound ID each voice was started for
// A gunshot voice is protected from being cut short. TR5's HK stops its
// firing sound (StopSoundEffect) as soon as its burst logic sees firing end,
// which for one tracked shot can be the very next frame; and a looping
// firing sound is stopped by the end-of-frame update unless renewed every
// frame. A gunshot voice plays its sample once, to the end.
double g_shotStart[kSlots];    // when a gunshot started in this voice (0 = none)
bool g_shotHeld[kSlots]{};     // looped-type gunshot kept alive until it ends
double g_tailUntil=0;          // sounds started right after a gunshot is stopped are its tail
int g_loggedStops=0;
constexpr double kShotProtectMs=1500;
// LaSlot: OrigVolume at +0.
constexpr uint32_t kSlotOrigVolume=0;
// APP::sampleIsPlaying(voice), next to sampleStop in tomb456.exe's table.
constexpr uint32_t kAppSampleIsPlaying=0x3C8;
using Fn_SampleIsPlaying=int32_t (__cdecl*)(int32_t);
int g_loggedResults=0;
int g_loggedTrace=0;
bool LearnedShot(int64_t sfx) {
    for(int i=0;i<g_learnedCount;++i) if(g_learned[i].sfx==sfx) return g_learned[i].hits>=2;
    return false;
}
void CountShotSfx(int64_t sfx) {
    for(int i=0;i<g_learnedCount;++i) if(g_learned[i].sfx==sfx) {
        if(++g_learned[i].hits==2) LogF("headaudio: sound %lld learned as a gunshot",static_cast<long long>(sfx));
        return;
    }
    if(g_learnedCount<16) g_learned[g_learnedCount++]={sfx,1};
}

int32_t Boost(int64_t volume,int percent) {
    const int64_t v=volume*percent/100;
    return int32_t(v>0x7FFF ? 0x7FFF : v<0 ? 0 : v);
}

using Fn_SoundEffect=int64_t (__cdecl*)(int64_t,const int32_t*,int64_t);
using Fn_GetPanVolume=void (__cdecl*)(void*);
// S_SoundPlaySample / S_SoundPlaySampleLooped(sample, volume, pitch, pan),
// returning the LaSlot index that started, or -1.
using Fn_PlaySample=int32_t (__cdecl*)(int32_t,uint32_t,uint32_t,int32_t);

double NowMs() {
    static const double perMs=[] { LARGE_INTEGER f;QueryPerformanceFrequency(&f);return double(f.QuadPart)/1000.0; }();
    LARGE_INTEGER t;QueryPerformanceCounter(&t);return double(t.QuadPart)/perMs;
}

// In first person the hidden game camera is never a usable microphone: it
// can sit in another room (sounds dropped by the room's water flag) or far
// behind. Keep the last head pose there instead of falling back to it.
bool ListenerFresh() {
    if(!g_listener.valid || !g_dll) return false;
    return GetTickCount64()-g_listener.tick<=250 || (FirstPersonActive() && GetTickCount64()-g_listener.tick<=5000);
}
bool ShotJustFired() { return g_shot.valid && NowMs()-g_shot.ms<kShotWindowMs; }

bool AtLara(const int32_t* pos) {
    if(!g_dll->laraItem) return false;
    const auto* item=*reinterpret_cast<uint8_t* const*>(g_base+g_dll->laraItem);
    return item && reinterpret_cast<const uint8_t*>(pos)==item+kItemPos;
}

// CamYRot as phd_LookAt stores it: minus the facing, as an unsigned 16-bit angle.
int32_t CamYRotFor(int16_t angle) { return int32_t(uint16_t(-int32_t(angle))); }

// Swaps the head pose into three position ints and CamYRot for one call.
class ScopedListener {
public:
    explicit ScopedListener(int32_t* position)
        : m_position(position),m_rot(reinterpret_cast<int32_t*>(g_base+g_build->camYRot)) {
        std::memcpy(m_savedPosition,m_position,sizeof(m_savedPosition));m_savedRot=*m_rot;
        m_position[0]=g_listener.x;m_position[1]=g_listener.y;m_position[2]=g_listener.z;
        *m_rot=CamYRotFor(g_listener.angle);
    }
    ~ScopedListener() { std::memcpy(m_position,m_savedPosition,sizeof(m_savedPosition));*m_rot=m_savedRot; }
private:
    int32_t* m_position;int32_t* m_rot;int32_t m_savedPosition[3];int32_t m_savedRot;
};

// THE UNDERWATER STATE OF SOUND. UpdateMike sets camera.underwater from the
// room of camera.pos, plays the underwater rumble while it is set, and
// SoundEffect drops every sound whose water flag differs from that room's.
// In first person camera.pos is the hidden chase camera, which can hang over
// (or in) a pool Lara has just climbed out of: the player then hears the
// underwater rumble and no gunshots, footsteps or anything else. For those
// two calls the camera's room is the room the player's head is in.
class ScopedHeadRoom {
public:
    ScopedHeadRoom() {
        if(!FirstPersonActive() || !ListenerFresh() || g_listener.room<0 || !g_dll->camera) return;
        m_room=reinterpret_cast<int16_t*>(g_base+g_dll->camera+kCameraRoom);
        m_saved=*m_room;*m_room=g_listener.room;
        if(m_saved!=g_listener.room && g_loggedRooms<8) {
            ++g_loggedRooms;
            LogF("headaudio: sound room %d (head) instead of game camera room %d",int(g_listener.room),int(m_saved));
        }
    }
    ~ScopedHeadRoom() { if(m_room) *m_room=m_saved; }
private:
    int16_t* m_room=nullptr;int16_t m_saved=0;
};

void __cdecl Detour_UpdateMike() {
    const ScopedHeadRoom room;
    g_mikeHook.Original<void (__cdecl*)()>()();
}

// Lara's own sounds (gunshots, footsteps, voice, reloads) are all played at
// lara_item->pos -- her feet. With the ears in her head in first person that
// point sits almost under the listener, so its left/right is noise. A shot
// fired just now is placed at its tracked muzzle instead; everything else of
// hers is centred a little ahead of the face.
bool LaraSoundSource(const int32_t* pos,int32_t out[5]) {
    if(!FirstPersonActive() || !AtLara(pos)) return false;
    std::memcpy(out,pos,20);
    if(ShotJustFired()) {
        out[0]=g_shot.x;out[1]=g_shot.y;out[2]=g_shot.z;
        if(g_loggedShots<4) {
            ++g_loggedShots;
            LogF("headaudio: shot sound from muzzle (%d,%d,%d), ears (%d,%d,%d) yaw %d",
                 out[0],out[1],out[2],g_listener.x,g_listener.y,g_listener.z,int(g_listener.angle));
        }
        return true;
    }
    const float a=float(g_listener.angle)*3.14159265f/32768.f;
    out[0]=g_listener.x+int32_t(std::lround(64.f*std::sin(a)));
    out[1]=g_listener.y;
    out[2]=g_listener.z+int32_t(std::lround(64.f*std::cos(a)));
    return true;
}

int64_t __cdecl Detour_SoundEffect(int64_t sfx,const int32_t* pos,int64_t flags) {
    const auto original=g_soundHook.Original<Fn_SoundEffect>();
    if(!g_dll) return original(sfx,pos,flags);
    // A null position is a deliberately centred sound (menus, the crossbow,
    // and some of Lara's guns, e.g. TR5's HK). One right at a shot, or one
    // learned as a gunshot, is that shot's: it is played from the muzzle.
    const bool recentShot=ShotJustFired();
    int32_t muzzle[5]{};
    if(!pos) {
        if(!(recentShot || LearnedShot(sfx))) {
            const bool savedLara=g_inLaraSound;const int64_t savedSfx=g_currentSfx;
            g_inLaraSound=true;g_currentSfx=sfx; // a shot just after may claim it
            const auto r=original(sfx,pos,flags);
            g_inLaraSound=savedLara;g_currentSfx=savedSfx;
            return r;
        }
        if(g_shot.valid && NowMs()-g_shot.ms<2000) {
            muzzle[0]=g_shot.x;muzzle[1]=g_shot.y;muzzle[2]=g_shot.z;pos=muzzle;
        }
    }
    const int percent=Cfg().gunshotVolume;
    const bool atLara=pos==muzzle || !pos || AtLara(pos);
    const bool tail=atLara && NowMs()<g_tailUntil;
    const bool shot=atLara && (recentShot || LearnedShot(sfx) || tail);
    if(atLara && recentShot && !tail) CountShotSfx(sfx);
    if(atLara && g_shot.valid && g_loggedTrace<40 && NowMs()-g_shot.ms<1000) {
        ++g_loggedTrace;
        LogF("headaudio: Lara sound %lld %.0f ms after the last shot%s",static_cast<long long>(sfx),NowMs()-g_shot.ms,
             shot ? " (gunshot)" : "");
    }
    const bool boost=percent!=100 && shot;
    const bool fresh=Cfg().headRelativeAudio && ListenerFresh();
    int32_t lara[5];
    if(fresh && pos && pos!=muzzle && LaraSoundSource(pos,lara)) pos=lara;
    const int saved=g_boostPercent;g_boostPercent=boost ? percent : 0;
    const bool savedShot=g_shotSound;g_shotSound=shot;
    const bool savedLara=g_inLaraSound;const int64_t savedSfx=g_currentSfx;
    g_inLaraSound=atLara;g_currentSfx=sfx;
    int64_t result;
    const ScopedHeadRoom room;
    const auto play=[&] {
        if(fresh) {
            ScopedListener listener(reinterpret_cast<int32_t*>(g_base+g_build->phdViewer));
            return original(sfx,pos,flags);
        }
        return original(sfx,pos,flags);
    };
    result=play();
    int stopped=0;
    if(shot && !result) {
        // The game refused the shot. Sounds marked "wait" do not start while
        // their previous copy still rings, so a quick follow-up shot is
        // silent. A shot Lara really fired always plays: stop the old copy.
        const auto stop=*reinterpret_cast<Fn_SampleStop const*>(Base()+L().app+kAppSampleStop);
        const uint64_t slots=g_base+g_build->laSlot;
        for(int i=0;i<kSlots && stop;++i) {
            auto* info=reinterpret_cast<int32_t*>(slots+uint64_t(i)*kSlotSize+kSlotSampleInfo);
            if(g_slotSfx[i]!=sfx || *info<0) continue;
            stop(i);*info=-1;g_boosted[i]=false;g_slotSfx[i]=-1;g_shotStart[i]=0;g_shotHeld[i]=false;++stopped;
        }
        if(stopped) result=play();
    }
    if(shot && g_loggedResults<1000) {
        ++g_loggedResults;
        LogF("headaudio: gunshot sound %lld%s %s%s (listener %s, %.0f units from the ears)",
             static_cast<long long>(sfx),pos==muzzle ? " (centred by the game, moved to the muzzle)" : "",result ? "played" : "REFUSED by the game",
             stopped ? " after stopping its previous copy" : "",
             fresh ? (GetTickCount64()-g_listener.tick<=250 ? "head" : "held head") : "game camera",
             fresh && pos ? std::sqrt(double(pos[0]-g_listener.x)*(pos[0]-g_listener.x)+double(pos[1]-g_listener.y)*(pos[1]-g_listener.y)+
                               double(pos[2]-g_listener.z)*(pos[2]-g_listener.z)) : -1.0);
    }
    g_boostPercent=saved;g_shotSound=savedShot;g_inLaraSound=savedLara;g_currentSfx=savedSfx;
    return result;
}

void __cdecl Detour_GetPanVolume(void* slot) {
    const auto original=g_panHook.Original<Fn_GetPanVolume>();
    if(!slot || !g_dll) { original(slot);return; }
    if(Cfg().headRelativeAudio && ListenerFresh()) {
        // camera.pos is a GAME_VECTOR: x, y, z at +0/+4/+8.
        ScopedListener listener(reinterpret_cast<int32_t*>(g_base+g_dll->camera));
        original(slot);
    } else original(slot);
    // Re-apply a gunshot's boost to the volume just recomputed from OrigVolume.
    const uint64_t first=g_base+g_build->laSlot,at=reinterpret_cast<uint64_t>(slot);
    if(at<first || at>=first+kSlots*kSlotSize || (at-first)%kSlotSize) return;
    if(!g_boosted[(at-first)/kSlotSize]) return;
    auto* volume=reinterpret_cast<int32_t*>(at+kSlotVolume);
    *volume=Boost(*volume,Cfg().gunshotVolume);
}

int32_t PlaySample(const hook::InlineHook& requested,int32_t sample,uint32_t volume,uint32_t pitch,int32_t pan) {
    const uint32_t native=volume;
    if(g_boostPercent) volume=uint32_t(Boost(volume,g_boostPercent));
    // A gunshot whose sample is marked looping plays once instead; it is
    // kept alive in HeadAudioUpdate until the sample ends.
    const bool once=g_shotSound && &requested==&g_playLoopHook;
    const hook::InlineHook& hook=once ? g_playHook : requested;
    int32_t slot=hook.Original<Fn_PlaySample>()(sample,volume,pitch,pan);
    // All 48 voices busy. The engine's fallback only replaces the quietest
    // voice when this sound is at least as loud, judged by the UNBOOSTED
    // volume; with the ears in Lara's head a nearby ambient loop or rumble
    // outranks her own gunshot and the shot is silently dropped. A shot she
    // really fired always plays: free the quietest other sound for it.
    if(slot<0 && g_shotSound) {
        const uint64_t slots=g_base+g_build->laSlot;
        int victim=-1;bool victimShot=true;int32_t quietest=INT32_MAX;
        for(int i=1;i<kSlots;++i) {
            const auto* at=reinterpret_cast<const uint8_t*>(slots+uint64_t(i)*kSlotSize);
            if(*reinterpret_cast<const int32_t*>(at+kSlotSampleInfo)<0) continue;
            const int32_t v=*reinterpret_cast<const int32_t*>(at+kSlotVolume);
            // Never cut another gunshot while any other sound could go.
            if(victim<0 || (victimShot && !g_boosted[i]) || (victimShot==g_boosted[i] && v<quietest)) {
                victim=i;victimShot=g_boosted[i];quietest=v;
            }
        }
        const auto stop=*reinterpret_cast<Fn_SampleStop const*>(Base()+L().app+kAppSampleStop);
        if(victim>=0 && stop) {
            stop(victim);
            *reinterpret_cast<int32_t*>(slots+uint64_t(victim)*kSlotSize+kSlotSampleInfo)=-1;
            g_boosted[victim]=false;g_shotStart[victim]=0;g_shotHeld[victim]=false;
            slot=hook.Original<Fn_PlaySample>()(sample,volume,pitch,pan);
            if(g_loggedSteals<4) {
                ++g_loggedSteals;
                LogF("headaudio: all voices busy; gunshot took voice %d from a %s sound (volume %d) -> slot %d",
                     victim,victimShot ? "gunshot" : "quieter",quietest,slot);
            }
        }
    }
    // Every start claims its slot, so a reused slot never keeps an old boost.
    if(slot>=0 && slot<kSlots) {
        g_boosted[slot]=g_boostPercent!=0;g_slotSfx[slot]=g_inLaraSound ? g_currentSfx : -1;
        g_shotStart[slot]=g_shotSound ? NowMs() : 0;g_shotHeld[slot]=g_shotSound && once;
        if(once && g_loggedStops<40) {
            ++g_loggedStops;
            LogF("headaudio: gunshot sound %lld is a looping sample; playing it once in slot %d",static_cast<long long>(g_currentSfx),slot);
        }
    }
    if(slot>=0 && slot<kSlots && g_inLaraSound && !g_boostPercent) {
        g_recent[g_recentNext]={slot,g_currentSfx,NowMs()};
        g_recentNext=(g_recentNext+1)%8;
    }
    if(g_boostPercent && slot>=0 && g_loggedBoosts<4) {
        ++g_loggedBoosts;
        LogF("headaudio: gunshot volume %u -> %u (%d%%) in slot %d",native,volume,g_boostPercent,slot);
    }
    return slot;
}
int32_t __cdecl Detour_PlaySample(int32_t sample,uint32_t volume,uint32_t pitch,int32_t pan) {
    return PlaySample(g_playHook,sample,volume,pitch,pan);
}
int32_t __cdecl Detour_PlaySampleLooped(int32_t sample,uint32_t volume,uint32_t pitch,int32_t pan) {
    return PlaySample(g_playLoopHook,sample,volume,pitch,pan);
}

using Fn_StopSoundEffect=void (__cdecl*)(int32_t);
void __cdecl Detour_StopSoundEffect(int32_t sfx) {
    const auto original=g_stopHook.Original<Fn_StopSoundEffect>();
    if(!g_dll || !g_build) { original(sfx);return; }
    // Hide young gunshot voices of this sound from the stop.
    const uint64_t slots=g_base+g_build->laSlot;
    int32_t hidden[kSlots];int count=0;bool gunshot=false;
    const double now=NowMs();
    for(int i=0;i<kSlots;++i) {
        auto* info=reinterpret_cast<int32_t*>(slots+uint64_t(i)*kSlotSize+kSlotSampleInfo);
        hidden[i]=-2;
        if(g_slotSfx[i]!=sfx || *info<0) continue;
        if(g_shotStart[i]>0) gunshot=true;
        if(g_shotStart[i]>0 && now-g_shotStart[i]<kShotProtectMs) { hidden[i]=*info;*info=-1;++count; }
    }
    original(sfx);
    for(int i=0;i<kSlots;++i) if(hidden[i]!=-2) *reinterpret_cast<int32_t*>(slots+uint64_t(i)*kSlotSize+kSlotSampleInfo)=hidden[i];
    // The game follows a stopped firing sound with its tail (TR5 HK: 68 then 69).
    if(gunshot) g_tailUntil=now+20;
    if(gunshot && g_loggedStops<40) {
        ++g_loggedStops;
        LogF("headaudio: game stopped gunshot sound %d; %d young copy(ies) kept playing",int(sfx),count);
    }
}

void RemoveAll() { g_soundHook.Remove();g_panHook.Remove();g_playHook.Remove();g_playLoopHook.Remove();g_mikeHook.Remove();g_stopHook.Remove(); }

void Unbind() {
    RemoveAll();
    g_dll=nullptr;g_build=nullptr;g_base=0;g_listener.valid=false;g_shot.valid=false;
    g_boostPercent=0;std::memset(g_boosted,0,sizeof(g_boosted));
    for(auto& r:g_recent) r.slot=-1;
    for(auto& v:g_slotSfx) v=-1;
}

bool BindHook() {
    const auto* dll=GameDllBound();const uint64_t base=GameDllBase();
    // Always bound: the first-person underwater fix needs SoundEffect and
    // UpdateMike even with head-relative panning and the boost off.
    const bool want=Cfg().enabled && dll && base && dll->camera;
    if(g_dll && (!want || dll!=g_dll || base!=g_base)) Unbind();
    if(!want) return false;
    if(g_dll) return true;
    if(base==g_failedBase) return false;
    const Build* build=nullptr;
    for(const auto& b:builds) if(b.stamp==dll->timestamp) build=&b;
    const bool ok=build &&
        g_soundHook.Install(reinterpret_cast<void*>(base+build->soundEffect),reinterpret_cast<void*>(&Detour_SoundEffect),
            sizeof(kSoundEffectPrologue),kSoundEffectPrologue,sizeof(kSoundEffectPrologue),"SoundEffect") &&
        g_panHook.Install(reinterpret_cast<void*>(base+build->getPanVolume),reinterpret_cast<void*>(&Detour_GetPanVolume),
            sizeof(kPanVolumePrologue),kPanVolumePrologue,sizeof(kPanVolumePrologue),"GetPanVolume") &&
        g_playHook.Install(reinterpret_cast<void*>(base+build->playSample),reinterpret_cast<void*>(&Detour_PlaySample),
            sizeof(kPlaySamplePrologue),kPlaySamplePrologue,sizeof(kPlaySamplePrologue),"S_SoundPlaySample") &&
        g_playLoopHook.Install(reinterpret_cast<void*>(base+build->playSampleLooped),reinterpret_cast<void*>(&Detour_PlaySampleLooped),
            sizeof(kPlaySamplePrologue),kPlaySamplePrologue,sizeof(kPlaySamplePrologue),"S_SoundPlaySampleLooped") &&
        g_mikeHook.Install(reinterpret_cast<void*>(base+build->updateMike),reinterpret_cast<void*>(&Detour_UpdateMike),
            sizeof(kUpdateMikePrologue),kUpdateMikePrologue,sizeof(kUpdateMikePrologue),"UpdateMike") &&
        g_stopHook.Install(reinterpret_cast<void*>(base+build->stopSoundEffect),reinterpret_cast<void*>(&Detour_StopSoundEffect),
            sizeof(kPlaySamplePrologue),kPlaySamplePrologue,sizeof(kPlaySamplePrologue),"StopSoundEffect");
    if(!ok) {
        RemoveAll();
        LogF("headaudio: unsupported %S build 0x%08X; native sound kept",dll->module,dll->timestamp);
        g_failedBase=base;return false;
    }
    g_dll=dll;g_build=build;g_base=base;
    for(auto& v:g_slotSfx) v=-1;
    for(int i=0;i<kSlots;++i) { g_shotStart[i]=0;g_shotHeld[i]=false; }
    LogF("headaudio: ready in %S (head-relative panning %s, gunshot volume %d%%)",dll->module,
         Cfg().headRelativeAudio ? "on" : "off",Cfg().gunshotVolume);
    return true;
}

} // namespace headaudio

void HeadAudioUpdate() {
    using namespace headaudio;
    // Keep looping-type gunshots alive until their single play ends: the
    // end-of-frame update stops a looping voice whose volume was not renewed.
    if(g_dll && g_build) {
        const auto playing=*reinterpret_cast<Fn_SampleIsPlaying const*>(Base()+L().app+kAppSampleIsPlaying);
        const uint64_t slots=g_base+g_build->laSlot;
        for(int i=0;i<kSlots;++i) {
            if(!g_shotHeld[i]) continue;
            auto* at=reinterpret_cast<int32_t*>(slots+uint64_t(i)*kSlotSize);
            if(at[kSlotSampleInfo/4]<0 || !playing || !playing(i) || NowMs()-g_shotStart[i]>5000) { g_shotHeld[i]=false;continue; }
            const int32_t v=g_boosted[i] ? Boost(at[kSlotOrigVolume/4],Cfg().gunshotVolume) : at[kSlotOrigVolume/4];
            if(at[kSlotVolume/4]<v) at[kSlotVolume/4]=v;
        }
    }
    if(GetTickCount64()-g_listener.tick>5000) g_listener.valid=false;
    if(!BindHook() || (!Cfg().headRelativeAudio && !FirstPersonActive())) { g_listener.valid=false;return; }
    // Zoomed optics and photo mode move the game camera on their own terms;
    // their native panning is kept.
    if(InInventory() || InTitle() || InFMV() || AppState(drva::app_off::photoMode) || IsOpticsZoomed()) {
        g_listener.valid=false;return;
    }
    if(!VR().active() || !VR().poseValid()) return;
    float rot[3][3]{},cam[3]{};
    if(!CameraViewFrame(rot,cam)) return;
    // The same composition the stereo views use (EyeView * world), at the
    // head centre; HeadView applies the first-person head-translation rule.
    const Affine view=Mul(VR().HeadView(),hkscope::WorldView(rot,cam));
    // Head position in the world: -R^T t.
    float p[3];
    for(int j=0;j<3;++j) p[j]=-(view.r[0][j]*view.r[0][3]+view.r[1][j]*view.r[1][3]+view.r[2][j]*view.r[2][3]);
    // Facing from the ears: TR yaw 0 faces +z and 90 degrees faces +x, so the
    // right ear points along (cos a, 0, -sin a). Row 0 is view +x in the world.
    const float rx=view.r[0][0],rz=view.r[0][2];
    if(!std::isfinite(p[0]) || !std::isfinite(p[1]) || !std::isfinite(p[2]) || rx*rx+rz*rz<1e-4f) return;
    const float yaw=std::atan2(-rz,rx);
    g_listener.x=int32_t(std::lround(p[0]));g_listener.y=int32_t(std::lround(p[1]));g_listener.z=int32_t(std::lround(p[2]));
    g_listener.angle=int16_t(int32_t(std::lround(yaw*32768.f/3.14159265f)));
    g_listener.valid=true;g_listener.tick=GetTickCount64();
    // The room the head is in, found from Lara's room as PortalCull does.
    g_listener.room=-1;
    const auto* lara=g_dll->laraItem ? *reinterpret_cast<uint8_t* const*>(g_base+g_dll->laraItem) : nullptr;
    if(lara && g_dll->getFloor && g_dll->numberRooms) {
        int16_t room=*reinterpret_cast<const int16_t*>(lara+kItemRoom);
        const int16_t rooms=*reinterpret_cast<const int16_t*>(g_base+g_dll->numberRooms);
        using Fn_GetFloor=void* (__cdecl*)(int32_t,int32_t,int32_t,int16_t*);
        if(room>=0 && room<rooms &&
           reinterpret_cast<Fn_GetFloor>(g_base+g_dll->getFloor)(g_listener.x,g_listener.y,g_listener.z,&room) &&
           room>=0 && room<rooms) g_listener.room=room;
    }
    // A few samples against the game's own camera, to confirm the convention:
    // CamYRot should be close to minus the listener yaw while the head faces
    // the same way as the camera.
    const uint64_t now=GetTickCount64();
    if(g_logged<6 && now>=g_nextLog) {
        ++g_logged;g_nextLog=now+10000;
        LogF("headaudio: listener yaw %d (game CamYRot %d -> yaw %d), ears at (%d,%d,%d), game camera (%.0f,%.0f,%.0f)",
             int(g_listener.angle),*reinterpret_cast<const int32_t*>(g_base+g_build->camYRot),
             int(int16_t(-*reinterpret_cast<const int32_t*>(g_base+g_build->camYRot))),
             g_listener.x,g_listener.y,g_listener.z,cam[0],cam[1],cam[2]);
    }
}

void HeadAudioShot(float x,float y,float z) {
    using namespace headaudio;
    if(!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) return;
    g_shot.x=int32_t(std::lround(x));g_shot.y=int32_t(std::lround(y));g_shot.z=int32_t(std::lround(z));
    g_shot.ms=NowMs();g_shot.valid=true;
    // Lara's sounds that started just before this shot are this shot's.
    for(auto& r:g_recent) {
        if(r.slot<0 || g_shot.ms-r.ms>kShotWindowMs) continue;
        CountShotSfx(r.sfx);
        if(Cfg().gunshotVolume!=100) g_boosted[r.slot]=true;
        if(g_loggedTrace<40) {
            ++g_loggedTrace;
            LogF("headaudio: Lara sound %lld started %.0f ms BEFORE the shot; boosted in slot %d",
                 static_cast<long long>(r.sfx),g_shot.ms-r.ms,r.slot);
        }
        r.slot=-1;
    }
}

void HeadAudioShutdown() {
    using namespace headaudio;
    Unbind();g_failedBase=0;
}

} // namespace tr
