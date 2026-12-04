Roomscale replacement

The active implementation is src/RoomscaleMotion.h plus
src/ControllerBodyAnchor.h. This directory contains its fit, behavior and replay
tests. The previous layered movement detectors are no longer imported by the
active adapter. Camera calibration, collision handling and limb IK are preserved.

The estimator fits a common stationary pivot to headset/controller poses over
short and longer intervals. Shared translation can overturn a short ambiguous
arc only when the longer trajectory is coherent. Step confirmation retains its
first observation and updates inferred history so accepted travel is not lost.
Confirmed walking uses headset displacement; controller evidence determines
whether that displacement is locomotion. Mesh catch-up is capped at 2 m/s.
Facing uses the median tracked orientation change once turn intent is confirmed.

Behavior tradeoffs
- A new turn requires roughly 8 degrees of shared rotation and a short confidence
  interval. Established turns follow the observed rotation. There is no cooldown
  requiring the player to wait after a turn before glancing.
- Uncertain steps may wait for additional trajectory evidence. Confirmation
  consumes the pending travel; rendered catch-up is bounded.
- Head/controller tracking does not directly measure feet. Replay results are
  evidence for these captures, not proof of perfect classification in all poses.

Validation
Run tools\build_roomscale_restart_tests.cmd from the repository root.
Its optional 123 argument tests the staged TR1-3 source with that collection's
body follower. Both commands also run reflected left/right recordings.
The seven recording checks include the full repeated-sidestep phase, earlier
planted glances, a previously missed left step and the earlier lateral case.
The repeated-step endpoint tolerances permit head/posture motion; they are not a
claim of exact measured foot positions. The old close-hand test's 47 cm bound was
corrected against its actual 44.25 cm input span; the new output is 44.09 cm.
The old recovery-active flag assertion now measures actual body turn instead.

The final checks comprise 231 analytic behavior assertions per collection,
27,043 physical-turn centering checks per collection, and 126,744 native System
recenter checks (TR4/5; 15/33 bones; armed/unarmed; 60/90/120 Hz), plus the rigid-fit
and stationary-pivot tests and the complete recorded/mirrored replays.

Build and installation records
build/roomscale-restart/validation.json records validation and source hashes.
build/roomscale-restart/installed.json records installed binary hashes and backup
location once installation completes. Active INIs are not overwritten.
build/roomscale-restart/backup.json locates the full pre-rewrite source backups.
New body-estimate log lines report the chosen motion, interval, pivot fit and
accepted position/facing so a subsequent headset report can be replayed.

November 29 follow-up
- Turn acquisition retains its pending angle through up to 300 ms of ambiguous
  evidence; output still changes only on supported turn samples. The 8 degree
  acquisition remains: lowering it admitted a recorded planted close-hand glance.
- The same pivot fit examines 40/80 ms intervals to suspend an active step when
  a new glance starts. A clear glance excludes already-consumed walking history
  from later step acquisition. The accepted endpoint remains available to resume
  real walking without repeatedly discarding its displacement.
- check_transitions.py replays the latest user-confirmed final glance, then
  constructs 72 transitions by prepending a known 40cm step in four directions,
  at two speeds and three sampling rates, to three starts within that glance.
  It checks both retained walking distance and false movement during the glance.
  Each collection also runs the reflected versions. This tests ordering, which
  the original separate action recordings did not cover adequately.
- These traces do not measure feet and do not establish universal accuracy.
  New headset verification is still needed, particularly for the reported mesh
  centering and turn acquisition under natural hand/body movement.

Natural-motion capture, November 29 afternoon
The user confirmed: moving-arm rotation, glance, sidestep, then mixed movement.
See tools/labelled_natural_roomscale_pose_capture.log and check_natural_motion.py.
The standard runner now gates on this capture as well. The currently installed
follow-up build FAILS these gates; the older pass summaries above do not imply
that this build is ready or that the reported behavior has been fixed.
Review measurements and approximate action boundaries are recorded in
build/roomscale-sequence-review/analysis.json and installed-gates.json.
Candidates in that directory are experiments only; no new build was installed.
