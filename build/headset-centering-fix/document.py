from pathlib import Path
p=Path('experimental/roomscale/README.txt');s=p.read_text().replace('build/headset-pivot-fix/123-work/src','build/headset-centering-fix/123-work/src').replace('build/headset-pivot-fix/validation.json','build/headset-centering-fix/validation.json')
s += '''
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
'''
p.write_text(s)
old=Path('build/headset-pivot-fix/negative-control.cmd').read_text().replace('headset-pivot-fix','headset-centering-fix')
Path('build/headset-centering-fix/negative-control.cmd').write_text(old)
