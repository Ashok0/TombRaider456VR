#pragma once
#include <string>

namespace tr::wetskin {
// Wet look for Lara's body after she leaves the water. uWetSkin holds a
// wetness per HD palette slot (36 slots, 4 per vec4), so only the parts that
// were in the water shine. All zero leaves every other draw unchanged.
// The fragment part is appended just before the final write, after the
// native lighting, fog and tint, and is skipped below the water surface.
inline bool Patch(std::string& vertex,std::string& fragment) {
    const std::string finish="fragColor = d;";
    if(vertex.find("uWetSkin")!=std::string::npos || fragment.find("uWetSkin")!=std::string::npos ||
       vertex.find("vec4 j = aLight;")==std::string::npos || vertex.find("index[3]")!=std::string::npos ||
       fragment.find("vec3 normal = normalize(vNormal);")==std::string::npos ||
       fragment.find("vec3 pos = vPos;")==std::string::npos ||
       fragment.find("in float vFog;")==std::string::npos ||
       fragment.find("in vec3 vWorldPos;")==std::string::npos ||
       fragment.find("vec3 getAmbient(vec3 n)")==std::string::npos ||
       fragment.find("uniform vec4 uLightPos[8];")==std::string::npos ||
       fragment.find(finish)==std::string::npos || fragment.find(finish)!=fragment.rfind(finish)) return false;
    const auto projection=vertex.find("gl_Position ="),vm=vertex.find("void main()"),fm=fragment.find("void main()");
    if(projection==std::string::npos || vm==std::string::npos || fm==std::string::npos) return false;
    vertex.insert(projection,
        "vWetSkin = 0.0;\n"
        "    for (int k=0;k<3;++k) {\n"
        "        int wetJoint=int(aLight[k]);\n"
        "        if (wetJoint>=0 && wetJoint<36) vWetSkin += aColor[k]*uWetSkin[wetJoint/4][wetJoint%4];\n"
        "    }\n    ");
    vertex.insert(vm,"uniform vec4 uWetSkin[9];\nout float vWetSkin;\n");
    fragment.insert(fragment.find(finish),R"GLSL(
    if (vWetSkin > 0.001 && !(uModelMatrix[3].y != 0.0 && uModelMatrix[3].y < vWorldPos.y)) {
        float wet = clamp(vWetSkin, 0.0, 2.0) * vFog;
        vec3 wetN = normalize(vNormal);
        vec3 wetV = normalize(-vPos);
        float wetNV = max(dot(wetN, wetV), 0.0);
        // Soaked skin and cloth are darker and slightly more saturated.
        float wetLuma = dot(d.rgb, vec3(0.299, 0.587, 0.114));
        vec3 wetBase = max(mix(vec3(wetLuma), d.rgb, 1.2), vec3(0.0)) * 0.78;
        d.rgb = mix(d.rgb, wetBase, min(wet, 1.0));
        // A thin water film: tight highlights from the scene lights...
        vec3 wetSpec = vec3(0.0);
        for (int i = 0; i < 8; i++) {
            float point = i == 0 ? uLightPos[0].w : 1.0;
            vec3 lv = uLightPos[i].xyz - vPos * point;
            float att = mix(1.0, min(((1024.0 / 6.0) * (1024.0 / 6.0)) / max(dot(lv, lv), 1.0), 2.0), point);
            lv = normalize(lv);
            vec3 h = normalize(lv + wetV);
            wetSpec += uLightCol[i].xyz * att * max(dot(wetN, lv), 0.0) * pow(max(dot(wetN, h), 0.0), 64.0);
        }
        // ...and a Fresnel sheen of the surroundings at grazing angles.
        float wetF = 0.02 + 0.98 * pow(1.0 - wetNV, 5.0);
        vec3 wetEnv = getAmbient(reflect(-wetV, wetN)) * wetF;
        d.rgb += (wetSpec * 3.0 + wetEnv * 1.5) * wet * uColor.rgb * d.a;
    }
)GLSL");
    fragment.insert(fm,"in float vWetSkin;\n");
    return true;
}
} // namespace tr::wetskin
