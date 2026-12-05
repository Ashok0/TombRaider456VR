#pragma once
namespace tr {
// Head-relative sound panning. Once per frame: bind the hooks and latch the
// headset's ear position and facing for the next frame's sounds.
void HeadAudioUpdate();
void HeadAudioShutdown();
// A shot really fired from this tracked muzzle (world units). Lara's sounds
// played in the next few milliseconds (the gunshot) are moved here.
void HeadAudioShot(float x,float y,float z);
}
