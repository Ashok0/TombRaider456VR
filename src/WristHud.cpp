#include "WristHud.h"
#include "Config.h"
#include "GameDll.h"
#include "InlineHook.h"
#include "Log.h"
#include "StereoMath.h"
#include "VRSystem.h"
#include "WristHudMath.h"

#include <windows.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstring>

namespace tr {
namespace {

// Hooked functions, in the order of the generated table's columns.
enum Fn { kDrawHealthBar, kCmdBegin, kAddQuad, kProcessString, kFnCount };
enum Data { kHealthBarTimer, kDataCount };
enum Site { kAmmoCount, kAmmoChange, kSiteCount };
constexpr size_t kSig = 12;
struct WristHudDll {
    uint32_t timestamp;
    // void DrawHealthBar(), S_CmdBegin(int shader, const int32* matrix3x4),
    // void* S_AddQuad(...) returning the quad's four 0x28-byte vertices,
    // ProcessString(record*). AddString is VRNativeMenu's hook; it reports to
    // WristHudAddString.
    uint32_t fn[kFnCount];
    uint32_t data[kDataCount];   // int32 health_bar_timer
    uint32_t ret[kSiteCount];    // return addresses of DrawGameInfo's ammo AddString calls
    uint8_t  stolen[kFnCount];   // whole RIP-free instructions, >= 5 bytes
    uint8_t  sig[kFnCount][kSig];
};
#include "WristHudAddresses.inl"
constexpr const char* kFnName[kFnCount] = {
    "DrawHealthBar", "S_CmdBegin", "S_AddQuad", "ProcessString"};

// An identity with a z translation of a few 1/16384 units: far too small to
// move anything, unambiguous at draw time. One tag per hand, so the draw can
// tell which panel it is for.
//
// FLOAT, unlike TR1-3. TR4/5's S_CmdFlush hands each item's matrix to app+0x2D0,
// which tomb456.exe's vidInit fills with vid_setModelFMatrix -- a straight copy
// of 12 floats into mModel_packed (TR1-3 use the fixed-point vid_setModelMatrix
// there). A fixed-point tag read as floats is a near-zero matrix: it never
// matches at draw time and collapses whatever it is applied to.
enum Panel { kLeftWrist, kRightHand, kPanelCount };
constexpr int32_t kTagUnits[kPanelCount] = {3, 5};
constexpr float kTagMatrix[kPanelCount][12] = {
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, kTagUnits[kLeftWrist] / 16384.0f},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, kTagUnits[kRightHand] / 16384.0f},
};

using Fn_DrawHealthBar = void (*)();
// The matrix is 12 floats in TR4/5 (see kTagMatrix); its type is only passed through.
using Fn_CmdBegin = void (*)(int, const void*);
using Fn_AddQuad = float* (*)(uint32_t, uint32_t, uint32_t);
// Forward every integer register: only the first is known to be used.
using Fn_ProcessString = void (*)(void*, void*, void*, void*);

hook::InlineHook g_hook[kFnCount];
const GameDllLayout* g_boundDll = nullptr;
uint64_t g_boundBase = 0, g_failedBase = 0;
const WristHudDll* g_row = nullptr;

// Which panel the 2D queueing in progress belongs to, or -1.
int g_capturing = -1;
// Each panel's most recent rectangle, in the 2D layer's own coordinates.
struct Rect {
    bool have = false;
    float r[4] = {};   // x0, y0, x1, y1
};
Rect g_rect[kPanelCount];
bool g_logged[kPanelCount] = {};
bool g_drewTagged = false;   // the draw in flight was sent to a hand

// Diagnostics, logged periodically from WristHudUpdate: where the pipeline
// stops if an element never reaches its hand.
struct Diag {
    unsigned captures[kPanelCount] = {};   // capturing calls
    unsigned quads[kPanelCount] = {};      // quads queued while capturing
    unsigned rects[kPanelCount] = {};      // captures that yielded a rectangle
    unsigned tagged[kPanelCount] = {};     // tagged CmdBegins
    unsigned drawn[kPanelCount] = {};      // tagged draws seen at EndDraw
    unsigned projected[kPanelCount] = {};  // tagged draws that reached the HUD branch
    unsigned ammoRecords = 0;              // AddString calls from the ammo sites
    unsigned addStrings = 0;               // AddString calls reported at all
} g_diag;
unsigned g_diagFrames = 0, g_diagReports = 0;

// The queued ammo records this frame, from AddString at the two call sites.
void* g_ammoRecord[kSiteCount] = {};

// Quads queued while capturing; S_AddQuad hands back vertices its caller fills
// in afterwards, so they are read once the capturing function has returned.
constexpr int kMaxQuads = 256;
constexpr size_t kVertexStride = 0x28;
float* g_quads[kMaxQuads];
int g_quadCount = 0;

void BeginCapture(int panel) {
    ++g_diag.captures[panel];
    g_capturing = panel;
    g_quadCount = 0;
}

// Ends the capture and returns the queued quads' bounding box, if any.
bool EndCapture(Rect& out) {
    if (g_capturing >= 0) g_diag.quads[g_capturing] += unsigned(g_quadCount);
    const int panel = g_capturing;
    g_capturing = -1;
    float x0 = FLT_MAX, y0 = FLT_MAX, x1 = -FLT_MAX, y1 = -FLT_MAX;
    for (int q = 0; q < g_quadCount; ++q) {
        for (int v = 0; v < 4; ++v) {
            const float* p = reinterpret_cast<const float*>(
                reinterpret_cast<const uint8_t*>(g_quads[q]) + v * kVertexStride);
            if (!std::isfinite(p[0]) || !std::isfinite(p[1])) continue;
            x0 = std::min(x0, p[0]);
            y0 = std::min(y0, p[1]);
            x1 = std::max(x1, p[0]);
            y1 = std::max(y1, p[1]);
        }
    }
    g_quadCount = 0;
    if (!(x1 > x0 && y1 > y0)) return false;
    if (panel >= 0) ++g_diag.rects[panel];
    out = {true, {x0, y0, x1, y1}};
    return true;
}

void Detour_DrawHealthBar() {
    BeginCapture(kLeftWrist);
    g_hook[kDrawHealthBar].Original<Fn_DrawHealthBar>()();
    Rect r;
    if (EndCapture(r)) g_rect[kLeftWrist] = r;
}

void Detour_ProcessString(void* record, void* a2, void* a3, void* a4) {
    int site = -1;
    if (record) {
        for (int s = 0; s < kSiteCount; ++s) {
            if (record == g_ammoRecord[s]) site = s;
        }
    }
    if (site < 0) {
        g_hook[kProcessString].Original<Fn_ProcessString>()(record, a2, a3, a4);
        return;
    }
    // Consumed: the record's slot is reused for other text next frame.
    g_ammoRecord[site] = nullptr;
    BeginCapture(kRightHand);
    g_hook[kProcessString].Original<Fn_ProcessString>()(record, a2, a3, a4);
    Rect r;
    // The panel is fitted to the count; the "+N" message only stands in for
    // it until a count has been seen, and otherwise shares its transform.
    if (EndCapture(r) && (site == kAmmoCount || !g_rect[kRightHand].have)) g_rect[kRightHand] = r;
}

void Detour_CmdBegin(int shader, const void* matrix) {
    if (g_capturing >= 0 && !matrix && Cfg().wristHud) {
        matrix = kTagMatrix[g_capturing];
        ++g_diag.tagged[g_capturing];
    }
    g_hook[kCmdBegin].Original<Fn_CmdBegin>()(shader, matrix);
}

float* Detour_AddQuad(uint32_t a, uint32_t b, uint32_t c) {
    float* quad = g_hook[kAddQuad].Original<Fn_AddQuad>()(a, b, c);
    if (g_capturing >= 0 && quad && g_quadCount < kMaxQuads) g_quads[g_quadCount++] = quad;
    return quad;
}

void* const kDetour[kFnCount] = {
    reinterpret_cast<void*>(&Detour_DrawHealthBar), reinterpret_cast<void*>(&Detour_CmdBegin),
    reinterpret_cast<void*>(&Detour_AddQuad), reinterpret_cast<void*>(&Detour_ProcessString)};

void Remove(bool mapped) {
    for (auto& h : g_hook) {
        if (mapped) h.Remove(); else h.Abandon();
    }
    g_boundDll = nullptr;
    g_boundBase = 0;
    g_row = nullptr;
    g_capturing = -1;
    g_quadCount = 0;
    for (auto& r : g_rect) r.have = false;
    for (auto& r : g_ammoRecord) r = nullptr;
}

bool Install(const GameDllLayout& d, uint64_t base) {
    g_row = nullptr;
    for (const auto& r : kWristHudDlls) {
        if (r.timestamp == d.timestamp) { g_row = &r; break; }
    }
    if (!g_row) return false;
    const auto at = [base](uint32_t rva) { return reinterpret_cast<void*>(base + rva); };
    // InlineHook only accepts an expected-byte window as long as the bytes it
    // steals, so each full signature is compared here first, before anything is
    // patched, and the installer re-checks the bytes it overwrites.
    for (int f = 0; f < kFnCount; ++f) {
        if (std::memcmp(at(g_row->fn[f]), g_row->sig[f], kSig) != 0) {
            LogF("wristhud: %s prologue does not match the expected %zu bytes", kFnName[f], kSig);
            return false;
        }
    }
    for (int f = 0; f < kFnCount; ++f) {
        if (!g_hook[f].Install(at(g_row->fn[f]), kDetour[f], g_row->stolen[f],
                               g_row->sig[f], g_row->stolen[f], kFnName[f])) return false;
    }
    return true;
}

// --- the panels ----------------------------------------------------------------

Affine FromHmd34(const vr::HmdMatrix34_t& m) {
    Affine a{};
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 4; ++c) a.r[r][c] = m.m[r][c];
    return a;
}

vr::HmdMatrix34_t ToHmd34(const Affine& a) {
    vr::HmdMatrix34_t m{};
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 4; ++c) m.m[r][c] = a.r[r][c];
    return m;
}

// A panel's pose in tracking space (OpenVR convention, metres). The right
// hand's is the left wrist's frame mirrored across the controller's x axis, so
// the same pitch/yaw/roll keys mean the same thing on both hands.
bool PanelPose(int panel, Affine& out) {
    vr::HmdMatrix34_t hand{};
    if (!VR().ControllerPose(panel == kLeftWrist ? 0 : 1, hand)) return false;
    const auto& c = Cfg();
    if (panel == kLeftWrist) {
        out = Mul(FromHmd34(hand), wristhud::PanelFromController(
            c.wristHudOffsetX, c.wristHudOffsetY, c.wristHudOffsetZ,
            c.wristHudPitch, c.wristHudYaw, c.wristHudRoll));
    } else {
        out = Mul(FromHmd34(hand), wristhud::MirrorX(wristhud::PanelFromController(
            -c.ammoHudOffsetX, c.ammoHudOffsetY, c.ammoHudOffsetZ,
            c.wristHudPitch, c.wristHudYaw, c.wristHudRoll)));
    }
    return true;
}

bool FacingCosine(float& cosine) {
    Affine panel;
    vr::HmdMatrix34_t head{};
    if (!PanelPose(kLeftWrist, panel) || !VR().HeadPose(head)) return false;
    const float eye[3] = { head.m[0][3], head.m[1][3], head.m[2][3] };
    cosine = wristhud::FacingCosine(panel, eye);
    return std::isfinite(cosine);
}

// The panel whose tag the draw in flight carries, or -1.
int TaggedPanel() {
    const mat4* model = VidState().model;
    if (!model) return -1;
    const float* m = model->m;
    if (!(std::fabs(m[0] - 1.0f) < 1e-4f && std::fabs(m[5] - 1.0f) < 1e-4f
          && std::fabs(m[10] - 1.0f) < 1e-4f
          && std::fabs(m[3]) < 1e-4f && std::fabs(m[7]) < 1e-4f)) return -1;
    for (int p = 0; p < kPanelCount; ++p) {
        const float z = kTagUnits[p] / 16384.0f;
        if (std::fabs(m[11] - z) < 0.5f / 16384.0f) return p;
    }
    return -1;
}

} // namespace

void WristHudAddString(const void* returnAddress, void* record) {
    if (!g_row || !record) return;
    ++g_diag.addStrings;
    const uintptr_t from = reinterpret_cast<uintptr_t>(returnAddress);
    for (int s = 0; s < kSiteCount; ++s) {
        if (from == g_boundBase + g_row->ret[s]) {
            g_ammoRecord[s] = record;
            ++g_diag.ammoRecords;
        }
    }
}

void WristHudUpdate() {
    const GameDllLayout* d = GameDllBound();
    const uint64_t base = GameDllBase();
    const bool want = Cfg().enabled && Cfg().wristHud && d && base;

    if (g_boundDll && (!want || d != g_boundDll || base != g_boundBase)) {
        const bool mapped = reinterpret_cast<uint64_t>(GetModuleHandleW(g_boundDll->module))
                            == g_boundBase;
        LogF("wristhud: unhooking %S", g_boundDll->module);
        Remove(mapped);
    }
    if (!want) return;

    if (!g_boundDll) {
        if (base == g_failedBase) return;
        g_boundDll = d;
        g_boundBase = base;
        if (!Install(*d, base)) {
            LogF("wristhud: %S (PE 0x%08X) could not be hooked -- health and ammo "
                 "stay on the flat HUD. Re-run tools\\gen_wrist_hud_addresses.py "
                 "after a game update.", d->module, d->timestamp);
            Remove(true);
            g_failedBase = base;
            return;
        }
        LogF("wristhud: hooked %S (%s) -- health bar goes to the left wrist, ammo to the "
             "right hand", d->module, d->name);
    }

    // Report the pipeline counters for a while: first after ~2 s, then every
    // ~60 s, so a hand that stays empty says where it stopped.
    ++g_diagFrames;
    if (g_diagReports < 6 && (g_diagReports == 0 ? g_diagFrames >= 180 : g_diagFrames >= 5400)) {
        const Diag& g = g_diag;
        LogF("wristhud diag: health captures=%u quads=%u rects=%u tagged=%u drawn=%u projected=%u | "
             "ammo display=%d strings=%u/%u captures=%u quads=%u rects=%u tagged=%u drawn=%u projected=%u",
             g.captures[0], g.quads[0], g.rects[0], g.tagged[0], g.drawn[0], g.projected[0],
             // DrawGameInfo queues the count only with this option bit set.
             (AppState(drva::app_off::cfgFlags) & 0x800000) ? 1 : 0,
             g.ammoRecords, g.addStrings, g.captures[1], g.quads[1], g.rects[1], g.tagged[1],
             g.drawn[1], g.projected[1]);
        ++g_diagReports;
        g_diagFrames = 0;
        g_diag = {};
    }

    // Turning the watch toward the eyes shows the bar. DrawHealthBar draws while
    // health_bar_timer > 0 and counts it down itself, so topping it up each
    // frame keeps the bar up for exactly as long as the wrist is raised.
    const float show = Cfg().wristHudShowDegrees;
    float cosine = -1;
    if (show > 0 && g_row && VR().poseValid() && !InInventory() && !InTitle() &&
        FacingCosine(cosine) &&
        cosine >= std::cos(std::min(show, 89.0f) * 3.14159265358979f / 180.0f)) {
        auto* timer = reinterpret_cast<int32_t*>(g_boundBase + g_row->data[kHealthBarTimer]);
        if (*timer < 2) *timer = 2;
    }
}

bool WristHudProjection(int eye, const mat4& ortho, mat4& out) {
    if (!g_boundDll || !Cfg().wristHud) return false;
    const int p = TaggedPanel();
    if (p < 0) return false;
    ++g_diag.projected[p];
    if (!g_rect[p].have) return false;
    Affine panel;
    if (!PanelPose(p, panel)) return false;
    const float* rc = g_rect[p].r;

    // The rectangle in the 2D layer's NDC. Ortho output has w == 1.
    const auto ndc = [&](float x, float y, float& nx, float& ny) {
        nx = ortho.m[0] * x + ortho.m[4] * y + ortho.m[12];
        ny = ortho.m[1] * x + ortho.m[5] * y + ortho.m[13];
    };
    float ax, ay, bx, by;
    ndc(rc[0], rc[1], ax, ay);
    ndc(rc[2], rc[3], bx, by);
    const float cx = 0.5f * (ax + bx), cy = 0.5f * (ay + by);
    const float hx = 0.5f * std::fabs(bx - ax), hy = 0.5f * std::fabs(by - ay);
    const float pw = rc[2] - rc[0], ph = rc[3] - rc[1];
    if (!(hx > 1e-5f) || !(hy > 1e-5f) || !(pw > 0) || !(ph > 0)) return false;

    // NDC rectangle -> panel. HudFlipY/FlipViewY flip it for the same reason
    // they flip the flat HUD's panel; both default on, giving yUp = +1.
    const float scale = LiveWorldUnitsPerMetre();
    const float width = p == kLeftWrist ? Cfg().wristHudWidthMetres : Cfg().ammoHudWidthMetres;
    const float W = 0.5f * std::max(width, 0.005f) * scale;
    const float H = W * ph / pw;
    const float yUp = (Cfg().hudFlipY ? 1.0f : -1.0f) * (Cfg().flipViewY ? 1.0f : -1.0f);
    const mat4 L = wristhud::PanelFromNdc(cx, cy, hx, hy, W, H, yUp);

    const Eye e = eye == 0 ? Eye::Left : Eye::Right;
    const Affine eyeFromPanel = VR().AnchoredEyeView(e, ToHmd34(panel));
    mat4 P{};
    VR().EyeProjection(e, 0.01f * scale, 64.0f * scale, P);
    out = Mul4(P, Mul4(AffineToMat4(eyeFromPanel), Mul4(L, ortho)));
    g_drewTagged = true;

    if (!g_logged[p]) {
        g_logged[p] = true;
        LogF("wristhud: first %s draw -- rect (%.0f,%.0f)-(%.0f,%.0f) px, "
             "NDC (%.3f,%.3f)-(%.3f,%.3f), panel %.0f x %.1f mm",
             p == kLeftWrist ? "health bar" : "ammo counter",
             rc[0], rc[1], rc[2], rc[3], ax, ay, bx, by,
             2.0f * W / scale * 1000.0f, 2.0f * H / scale * 1000.0f);
    }
    return true;
}

void WristHudEndDraw() {
    if (g_boundDll) {
        const int p = TaggedPanel();
        if (p >= 0) ++g_diag.drawn[p];
    }
    if (!g_drewTagged) return;
    g_drewTagged = false;
    if (mat4* model = VidState().model; model && TaggedPanel() >= 0) model->m[11] = 0.0f;
}

void WristHudShutdown() {
    if (g_boundDll) {
        const bool mapped = reinterpret_cast<uint64_t>(GetModuleHandleW(g_boundDll->module))
                            == g_boundBase;
        Remove(mapped);
    }
    g_failedBase = 0;
    for (auto& l : g_logged) l = false;
}

} // namespace tr
