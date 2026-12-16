// WristHud.h -- the "Hand HUD": TR4/5's health bar on the back of the left
// wrist and its ammo counter over the right hand. Ported from TombRaider123VR,
// whose engine queues 2D the same way.
//
// HOW AN ELEMENT IS SINGLED OUT
//
// Nothing 2D draws immediately. S_CmdBegin(shader, matrix) opens a command
// item, S_AddQuad appends a quad (its four 0x28-byte vertices, screen x,y as
// floats at +0/+4, filled in by the caller after it returns), and S_CmdFlush
// later replays the items through the APP vtable -- scissor, shader,
// app+0x2D0 = vid_setModelFMatrix(item matrix), draw. The item matrix is 12
// FLOATS here (TR1-3's is 1/16384 fixed point), a null one means identity, and
// consecutive items with the same shader and matrix merge.
//
// While an element is being queued, S_CmdBegin is handed a TAGGED identity
// instead of null: identity plus a few fixed-point units of z translation,
// one value per hand. That forces the element into items of its own, and at
// draw time the tag is visible in vid_state.model. The 2D paths discard ortho
// z, so the tag moves nothing on screen.
//
//   health bar   DrawHealthBar -> S_DrawHealthBar(2) -> DrawBar_HD/OG ->
//                S_CmdBegin + S_AddRect -> S_InsertGourPolyQuad -> S_AddQuad
//   ammo         DrawGameInfo queues the count (and the "+N" pickup message)
//                with AddString; the record AddString returns at those two
//                call sites is recognised when PrintDrawStrings hands it to
//                ProcessString -> DrawChar -> S_CmdBegin + S_AddQuad.
//                AddString is already hooked by VRNativeMenu, so that detour
//                reports each call to WristHudAddString instead of a second
//                hook on the same bytes.
//
// WHERE IT GOES
//
// The quads' vertices, read back once the element has been queued, give its
// screen rectangle. At draw time that rectangle, through the HUD's own ortho
// matrix, is stretched onto a small panel fixed to a controller:
//
//   Q = P_eye * EyeFromPanel * L_panel * P_o
//
// EyeFromPanel is VRSystem::AnchoredEyeView of the panel's tracking-space
// pose, so the element stays glued to the real hand whatever the game camera
// is doing. The ammo panel is fitted to the count string; the "+N" message
// shares its transform, so it keeps its place beside the count.
#pragma once

#include "Engine.h"

namespace tr {

// Bind or drop the game-DLL hooks to match the DLL now loaded and the ini, and
// force the health bar visible while the watch face is turned toward the eyes.
// Call once per frame, after GameDllUpdate().
void WristHudUpdate();

// Called from validate_draw's flat 2D path. When the draw about to run carries
// a hand tag and that hand's pose is available, writes its projection to `out`
// and returns true. `ortho` is the engine's own 2D projection.
bool WristHudProjection(int eye, const mat4& ortho, mat4& out);

// Called after a draw has gone out to every eye. If it was tagged, clears the
// tag from the CPU copy of the model matrix, so a later 2D draw that does not
// set a model matrix of its own cannot be mistaken for it.
void WristHudEndDraw();

// From VRNativeMenu's AddString detour: the game caller's return address and
// the record AddString returned. Notes the ammo strings' records.
void WristHudAddString(const void* returnAddress, void* record);

void WristHudShutdown();

} // namespace tr
