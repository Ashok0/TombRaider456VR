Headset-driven roomscale (2026-11-29)

The active tracking adapter is src/ControllerBodyAnchor.h. It no longer imports
RoomscaleMotion.h or uses turn/step/glance classification. Its legacy type name
is retained for integration compatibility. Controllers drive hands, not root
movement. The HMD supplies the facing target and geometric neck-pivot translation.

FirstPerson.cpp DragBody consumes the remaining horizontal neck-pivot offset
through the existing native collision sweep, independent of full-body IK and
controller tracking. It retains the configured positional deadzone and movement
speed cap. The VR origin consumes only accepted, displayed movement once.
Vertical calibration, body proportions and collision queries are unchanged.

This follows the design of REFramework's update_player_roomscale and
update_player_body_rotation at revision 22c713cef9372b918c08d3c0550fcec0ea6714e4.
TR keeps its own sweep/consumption implementation, not RE Engine's transform
writes or native IkLeg. This is a conceptual adaptation, not a code transplant.

Behavior contract
- Body translation is the HMD position minus the change in its neck-to-eye
  lever. The existing FirstPersonRoomscaleNeckMetres sets the forward lever;
  its vertical component is 8 cm at the default 15 cm forward distance. Full
  HMD orientation accounts for yaw, pitch and roll. This is an anatomical
  approximation, not a feet/step/glance classifier or a fitted motion history.
- The camera retains the raw HMD pose. The neck arc affects neither camera
  tracking nor vertical calibration. Body rendering and collision consumption
  share the corrected horizontal pivot, including when full-body IK is off.
- Walking while turning remains direct translation; no controller gate or
  confirmation delay is introduced.
- Headset yaw supplies a smooth body-facing target; there is no 8-degree
  acquisition gate or controller agreement requirement. Glances can turn the body.
- Rotation about a stationary neck pivot cannot invent pelvis translation.
  The old fixed-eye rotation fixture did not model the real headset arc.
- Hand tracking loss or independent arm gestures cannot veto roomscale.
- Camera height and recentering keep their existing ownership.

Validation
  tools\build_headset_pivot_tests.cmd
  tools\build_headset_pivot_tests.cmd 123
  tools\build_headset_roomscale_runtime_tests.cmd
  build\glance-tail-fix\runtime.cmd
The 123 argument uses build/headset-centering-fix/123-work/src (staged from the
actual TR1-3 tree). The restart runner now forwards to the headset tests.
Tests replay the previous recordings, latest reported rotation capture and
their mirrors, preserving full HMD orientation including roll;
old assertions demanding zero movement during genuine HMD displacement no
longer describe the requested behavior. Runtime tests exercise the TR4/5 native
sweep with IK on/off and controllers absent, plus final mesh and recenter height.
They are not a substitute for trying both builds in the headset.

Historical classifier experiments
The old fit/behavior/replay scripts and strict glance/turn/step acceptance
checks are retained for investigation. behavior_test.cpp and replay.cpp now
explicitly include legacy/ControllerBodyAnchor.h so they cannot be mistaken for
tests of the active policy. legacy/README-before-headset-following.txt preserves
the prior contract and its known failures. src/RoomscaleMotion.h is inactive.

Build and installation evidence: build/headset-centering-fix/validation.json and
installed.json. Both installed DLL/PDB pairs and TR1-3 source edits are backed
up before deployment; active INIs are preserved.

Pivot regression coverage
The geometric fixture rotates a headset around a fixed neck through yaw,
pitch and roll, with and without simultaneous translation. It reproduces the
old build's defect (the saved old header fails the new fixture). Runtime tests
also check the final mesh at intermediate angles, not just 360-degree endpoints,
and collision-root consumption with IK on/off and both controllers missing.
The recorded captures have no measured neck/foot ground truth; they validate
pose accounting and controller independence, not exact user anatomy.

Centering/heading follow-up (latest active policy)
- Body heading uses horizontal forward/gaze projection, not the horizontal
  right axis. A rolled right axis leaks tilt into yaw when looking down.
  Within the near-vertical singularity, retain the last heading (enter below
  horizontal length 0.10, resume above 0.15); camera orientation stays raw.
- neckReference is a physical tracking-space reference. Virtual heading
  changes no longer rewrite it. World-space conversion already owns those
  changes, and rewriting the reference made later body centering history-dependent.
- Delayed automatic standing calibration preserves the horizontal eye/pivot,
  horizontal ground-eye fit and outstanding collision-consumption counters.
  Explicit user recenter still resets the requested origin.
- Runtime coverage now includes walking with virtual turns and the delayed
  automatic calibration after walking/turning. The pre-fix calibration path
  failed the new horizontal-mesh continuity assertion. The patched path passes.
