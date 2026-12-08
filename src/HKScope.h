#pragma once
#include "StereoMath.h"
namespace tr {
bool HKScopeBeginCapture();
void HKScopeEndCapture();
bool HKScopeCapturing();
void HKScopeProjection(mat4& projection,bool sky);
void HKScopeCaptureViewport();
void HKScopePresent();
// After this frame's lens capture and before HKScopePresent: the lens target,
// its size, the game-view-to-lens-view transform and the lens projection.
bool HKScopeDecalTarget(unsigned& fbo,int& size,Affine& delta,float zNear,float zFar,mat4& projection);
void HKScopeShutdown();
}
