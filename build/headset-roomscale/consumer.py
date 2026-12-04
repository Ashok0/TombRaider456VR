from pathlib import Path
for source in [Path('src'),Path('build/headset-roomscale/123-work/src')]:
 p=source/'FirstPerson.cpp';s=p.read_text();start=s.index('    Vec pending;',s.index('// Consume horizontal HMD displacement'))
 end=s.index('    const float scale = LiveWorldUnitsPerMetre();',start)
 s=s[:start]+'''    Vec pending;
    VR().FirstPersonViewOffset(pending.x,pending.z);
'''+s[end:]
 start=s.index('    Vec request=DragRequest(pending,Cfg().firstPersonRoomscaleDeadzoneMetres);',start)
 end=s.index('    const Vec requested=',start)
 s=s[:start]+'''    // This consumer is independent of whether full-body IK is enabled.
    // Keep the existing positional deadzone, speed cap and collision sweep.
    auto settings=BodyFollowSettings();
    settings.leanRadius=std::clamp(Cfg().firstPersonRoomscaleDeadzoneMetres,0.f,settings.leanRadius);
    settings.leanRelease=std::min(settings.leanRelease,settings.leanRadius*.5f);
    const auto follow=g_roomscaleFollower.Request({pending.x,0,pending.z},Elapsed(g_roomscaleFollowTime),settings);
    const Vec request{follow.x,follow.z};
'''+s[end:];p.write_text(s)
