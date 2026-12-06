#pragma once
// Lara stays wet after leaving the water and drips from where she was wet.
//
// TR4/TR5 already track wetness: GetAllLaraMatrices sets lara.wet[joint] to
// 252 for every joint that is under water, and TriggerLaraDrips turns that
// into drips. Those native drips are one-pixel lines that last a few frames,
// which is next to invisible in a headset. This keeps the native wetness as
// the source, holds it for longer, and renders the drops as real 3D streaks in
// each eye, depth-tested against the scene, falling under gravity to the floor.
// In first person, hand drips follow the tracked controllers.
namespace tr {
// Advance and draw; call once per frame from ogl_present.
void WetDripsPresent();
void WetDripsShutdown();
// Wet sheen strength per Lara mesh (15, in her mesh order) for the body
// shader; false when she is dry or WetSkin is 0.
bool WetSkinLevels(float out[15]);
} // namespace tr
