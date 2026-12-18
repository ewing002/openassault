#include "renderer.h"
#include "../assets/hdtex.h"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <cstring>
#include <cstddef>
#include <cstdint>
#include <array>
#include <cmath>
#include <vector>
#include <algorithm>

namespace xa {
namespace {
const char* kVS = R"(#version 330 core
layout(location=0) in vec3 aPos;
layout(location=1) in vec2 aUV;
layout(location=2) in float aLayer;
layout(location=3) in vec4 aColor;
layout(location=4) in vec3 aNormal;
layout(location=5) in float aPart;
layout(location=6) in float aMode;
layout(location=7) in float aStack;
uniform mat4 uVP; uniform mat4 uModel; uniform mat4 uParts[64]; uniform vec3 uEye;
out vec2 vUV; flat out float vLayer; out vec4 vColor; out vec3 vN; out vec3 vWorld; flat out float vMode; flat out float vCull;
void main(){
  mat4 m = uModel * uParts[int(aPart + 0.5)];
  vec4 wp = m * vec4(aPos,1.0);
  int mode = int(aMode + 0.5);
  vec3 d = wp.xyz - uEye;
  float len = length(d);
  float pull = 0.0;
  if (mode == 4 || mode == 5) {
    // Shadows on the ground (blob shadows, painted building shadows) lie in or slightly below the terrain, which is
    // triangulated differently: slide them along the view ray towards the eye. The projection stays the same, only
    // the depth changes, by an amount that does not depend on the slope or the depth precision (no crawling).
    pull = 0.15 + 0.004 * len;
  }
  // Polygons of one model lying on top of each other in one plane (stripes on a vehicle, overlapping floor pieces):
  // the original paints them in list order, so the later one is always in front.
  float stackN = aStack >= 99.5 ? aStack - 100.0 : aStack;
  vCull = aStack >= 99.5 ? 1.0 : 0.0;
  pull += stackN * (0.02 + 0.001 * len);
  if (pull > 0.0 && len > 0.0) wp.xyz -= d * (min(pull, 0.6 * len) / len);
  vWorld = wp.xyz; vN = mat3(m) * aNormal;
  vUV = aUV; vLayer = aLayer; vColor = aColor; vMode = aMode;
  gl_Position = uVP * wp;
})";
// Modes: 0 opaque, 1 colour-keyed, 2 additive, 3 translucent, 4 shadow, 5 opaque ground shadow of a building.
// Transparent modes output premultiplied alpha (blend ONE, ONE_MINUS_SRC_ALPHA).
const char* kFS = R"(#version 330 core
in vec2 vUV; flat in float vLayer; in vec4 vColor; in vec3 vN; in vec3 vWorld; flat in float vMode; flat in float vCull;
uniform sampler2DArray uTex; uniform vec3 uEye; uniform vec3 uSun; uniform vec2 uFog; uniform vec3 uFogColor; uniform float uLit;
uniform float uScroll; uniform float uLand; uniform float uSkyFog; uniform float uWater; uniform int uWaterN; uniform float uWaterL[32];
out vec4 frag;
float hsh(vec2 p) { return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453); }
float vnz(vec2 p) {   // value noise 0..1
  vec2 i = floor(p), f = fract(p); f = f * f * (3.0 - 2.0 * f);
  return mix(mix(hsh(i), hsh(i + vec2(1.0, 0.0)), f.x), mix(hsh(i + vec2(0.0, 1.0)), hsh(i + vec2(1.0, 1.0)), f.x), f.y);
}
void main(){
  int mode = int(vMode + 0.5);
  // the geometric normal of the model's winding points away from the visible side
  if (vCull > 0.5 && dot(vN, uEye - vWorld) > 0.0) discard;
  vec4 c = vColor;
  if (vLayer >= 0.0) {
    vec2 uv = vUV; bool isWater = false;
    if (uWater >= 0.0) for (int k = 0; k < uWaterN; k++) if (abs(vLayer - uWaterL[k]) < 0.5) isWater = true;
    vec4 t = texture(uTex, vec3(uv, vLayer));
    if (uLand > 0.5) {   // OpenAssault extra (Enhanced): landscape pages do not match at their borders (worse with HD): blur near the page edge
      float e = min(min(uv.x, 1.0 - uv.x), min(uv.y, 1.0 - uv.y));
      float bw = 1.0 - smoothstep(0.0, 0.06, e);
      if (bw > 0.0) t = mix(t, texture(uTex, vec3(uv, vLayer), 3.0), 0.9 * bw);
    }
    if (isWater) {   // OpenAssault extra (Enhanced gameplay and visuals): the water ripples
      // a water page is shared with the bank (grass): only water-coloured texels (teal / blue / white-blue, not olive) ripple
      float wa = smoothstep(0.35, 0.62, t.b / max(t.g, 0.02)) * smoothstep(0.98, 1.22, t.b / max(t.r, 0.02)); wa *= smoothstep(0.2, 0.45, abs(normalize(vN).z));   // water lies flat   // grey (road) and olive (grass) texels stay still
      float dist = length(uEye - vWorld);
      float g = 0.6 * sin(vWorld.x * 0.28 + vWorld.y * 0.17 + uWater * 1.0) + 0.5 * sin(-vWorld.x * 0.21 + vWorld.y * 0.33 - uWater * 0.8) + 0.4 * sin(vWorld.x * 0.12 - vWorld.y * 0.41 + uWater * 1.3);   // near ripples (crossing waves)
      float gl = 0.6 * sin(vWorld.x * 0.07 + vWorld.y * 0.05 + uWater * 0.5) + 0.5 * sin(-vWorld.x * 0.06 + vWorld.y * 0.09 - uWater * 0.4) + 0.4 * sin(vWorld.x * 0.03 - vWorld.y * 0.11 + uWater * 0.6);   // long swell, stays visible far away
      float gm = 0.6 * sin(vWorld.x * 0.19 + vWorld.y * 0.12 + uWater * 0.9) + 0.5 * sin(-vWorld.x * 0.14 + vWorld.y * 0.22 - uWater * 0.7);   // mid-size waves
      float wn = 1.0 - smoothstep(40.0, 200.0, dist), wm = 1.0 - smoothstep(150.0, 800.0, dist), wl = 1.0 - smoothstep(500.0, 2500.0, dist);
      float gf = 0.5 * sin(vWorld.x * 1.6 + vWorld.y * 0.9 + uWater * 2.2) + 0.5 * sin(-vWorld.x * 1.1 + vWorld.y * 1.9 - uWater * 1.8);   // fine ripples right below the helicopter
      float wf = 1.0 - smoothstep(15.0, 70.0, dist);
      t.rgb *= 1.0 + wa * 0.13 * wf * gf;
      t.rgb *= 1.0 + wa * (-0.08 * wl + 0.16 * wn * g + 0.22 * wm * gm + 0.34 * wl * gl + 0.16 * wn * pow(max(g - 0.4, 0.0), 2.0));
      // sky sheen at grazing angles: the far water reflects the sky in moving streaks
      float graz = 1.0 - abs(normalize(uEye - vWorld).z);
      float sheen = wa * pow(graz, 3.0) * clamp(0.55 + 0.9 * (0.5 * gm + 0.5 * gl) + 0.5 * wm * g, 0.0, 1.0);
      t.rgb = mix(t.rgb, vec3(0.70, 0.80, 0.88), 0.45 * sheen);
      // sun glitter: the slope of the wave set tilts the normal, a low sun gives sharp moving highlights (also far away)
      float fx = 1.0 - smoothstep(60.0, 450.0, dist), fm = 1.0 - smoothstep(300.0, 1600.0, dist);
      vec2 pp = vWorld.xy;   // irregular slopes from value noise (a few sines make a regular grid of highlights)
      vec2 sl = fm * 0.30 * (vec2(vnz(pp * 0.11 + vec2(uWater * 0.35, 0.0)), vnz(pp * 0.11 + vec2(31.7, uWater * 0.3))) - 0.5)
              + 0.22 * (vec2(vnz(pp * 0.035 + vec2(uWater * 0.15, 7.0)), vnz(pp * 0.035 + vec2(-12.0, uWater * 0.12))) - 0.5)
              + fx * 0.40 * (vec2(vnz(pp * 0.45 + vec2(uWater * 0.9, 3.0)), vnz(pp * 0.45 + vec2(57.1, uWater * 0.8))) - 0.5);
      vec3 nv = normalize(vec3(-sl, 1.0)), Lg = normalize(vec3(0.4, 0.3, 0.42)), Hg = normalize(Lg + normalize(uEye - vWorld));
      float glit = pow(max(dot(nv, Hg), 0.0), 60.0) + 0.2 * pow(max(dot(nv, Hg), 0.0), 16.0);
      vec4 tb = texture(uTex, vec3(uv, vLayer), 4.0);   // blurred: the glitter must not show the texels
      float wab = smoothstep(0.35, 0.62, tb.b / max(tb.g, 0.02)) * smoothstep(0.98, 1.22, tb.b / max(tb.r, 0.02)) * smoothstep(0.2, 0.45, abs(normalize(vN).z));
      t.rgb += vec3(1.0, 0.97, 0.9) * 0.7 * glit * wab * wab;
      // shore foam: where the page blends from water to bank, animated white streaks
      float wc = smoothstep(0.35, 0.62, tb.b / max(tb.g, 0.02)) * smoothstep(0.98, 1.22, tb.b / max(tb.r, 0.02));
      float edge = 4.0 * wc * (1.0 - wc) * smoothstep(0.2, 0.45, abs(normalize(vN).z));
      float fz = 0.5 + 0.25 * sin(vWorld.x * 0.9 + vWorld.y * 0.6 + uWater * 1.7) + 0.25 * sin(-vWorld.x * 0.7 + vWorld.y * 1.3 - uWater * 1.3);
      t.rgb = mix(t.rgb, vec3(0.92, 0.96, 0.98), clamp(0.6 * edge * fz * (1.0 - smoothstep(200.0, 1200.0, dist)), 0.0, 0.8));
    }
    if (mode == 1 && t.a < 0.5) discard;
    c = vec4(t.rgb * vColor.rgb, 1.0);
  }
  else if (uWater >= 0.0 && uWaterN > 0) {   // untextured water pieces (river edges): same ripple, colour and flatness gated
    float wa = smoothstep(0.35, 0.62, c.b / max(c.g, 0.02)) * smoothstep(0.98, 1.22, c.b / max(c.r, 0.02)) * smoothstep(0.7, 0.9, abs(normalize(vN).z));
    float dist = length(uEye - vWorld);
    float g = 0.6 * sin(vWorld.x * 0.28 + vWorld.y * 0.17 + uWater * 1.0) + 0.5 * sin(-vWorld.x * 0.21 + vWorld.y * 0.33 - uWater * 0.8);
    float gf = 0.5 * sin(vWorld.x * 1.6 + vWorld.y * 0.9 + uWater * 2.2) + 0.5 * sin(-vWorld.x * 1.1 + vWorld.y * 1.9 - uWater * 1.8);
    float gm = 0.6 * sin(vWorld.x * 0.19 + vWorld.y * 0.12 + uWater * 0.9) + 0.5 * sin(-vWorld.x * 0.14 + vWorld.y * 0.22 - uWater * 0.7);
    c.rgb *= 1.0 + wa * (0.13 * (1.0 - smoothstep(15.0, 70.0, dist)) * gf + 0.16 * (1.0 - smoothstep(40.0, 200.0, dist)) * g + 0.22 * (1.0 - smoothstep(150.0, 800.0, dist)) * gm);
  }
  // OpenAssault extra (Enhanced gameplay and visuals): energy barriers - textured gates and the plain blue translucent walls -
  // get bright bands rising over them and a slow pulse
  if (uScroll >= 0.0) {
    float w = 0.5 + 0.5 * sin(vWorld.z * 1.6 - uScroll * 5.0);
    float pulse = 0.85 + 0.15 * sin(uScroll * 3.0 + vWorld.x * 0.2 + vWorld.y * 0.2);
    c.rgb *= (0.5 + 1.0 * w * w) * pulse;
  }
  float d = length(vWorld - uEye);
  float f = clamp((d - uFog.x) / max(uFog.y - uFog.x, 1.0), 0.0, 1.0);
  if (mode == 2) { frag = vec4(c.rgb * (1.0 - f), 0.0); return; }
  if (mode == 4) { float lum = max(c.r, max(c.g, c.b)); frag = vec4(0.0, 0.0, 0.0, lum > 0.03 ? 0.45 * (1.0 - f) : 0.0); return; }
  vec3 n = normalize(vN);
  float l = mix(1.0, 0.55 + 0.45 * abs(dot(n, uSun)), uLit);
  vec3 col = mix(c.rgb * l, uFogColor, f);
  // OpenAssault extra (Enhanced gameplay and visuals): the sky's lower part turns into the fog colour towards the horizon,
  // so landscape fogged out in the distance does not stand against the clear sky as a flat grey slab
  if (uSkyFog > 0.5) { float h = clamp(1.0 - normalize(vWorld - uEye).z / 0.7, 0.0, 1.0); col = mix(col, uFogColor, h * sqrt(h)); }
  if (mode == 3) { frag = vec4(col * 0.5, 0.5); return; }
  frag = vec4(col, 1.0);
})";

const char* kSpriteVS = R"(#version 330 core
layout(location=0) in vec3 aPos; layout(location=1) in vec3 aUVL; layout(location=2) in float aAlpha;
uniform mat4 uVP; out vec3 vUVL; out float vAlpha; out vec3 vWorld;
void main(){ vUVL = aUVL; vAlpha = aAlpha; vWorld = aPos; gl_Position = uVP * vec4(aPos,1.0); })";
const char* kSpriteFS = R"(#version 330 core
in vec3 vUVL; in float vAlpha; in vec3 vWorld; uniform sampler2DArray uTex; uniform vec3 uEye; uniform vec2 uFog;
out vec4 frag;
void main(){ vec3 c = texture(uTex, vUVL).rgb; float f = clamp((length(vWorld-uEye) - uFog.x) / max(uFog.y - uFog.x, 1.0), 0.0, 1.0);
  frag = vec4(c * vAlpha * (1.0 - f), 0.0); })";
const char* kHudVS = R"(#version 330 core
layout(location=0) in vec2 aPos; layout(location=1) in vec4 aColor; layout(location=2) in vec3 aUV;
out vec4 vColor; out vec3 vUV;
void main(){ vColor = aColor; vUV = aUV; gl_Position = vec4(aPos, 0.0, 1.0); })";
const char* kHudFS = R"(#version 330 core
in vec4 vColor; in vec3 vUV; uniform sampler2D uTex; out vec4 frag;
void main(){ vec4 c = vColor; if (vUV.z > 0.5) c *= texture(uTex, vUV.xy); if (c.a < 0.01) discard; frag = c; })";

// The shaders are written for desktop GL 3.3. For ES 3.0: its version line and precisions, and the part matrices as three
// rows each (64 mat4 are 256 vectors, all a vertex shader is sure to have there).
std::string esSource(const char* src) {
    std::string s = src;
    auto replace = [&](const std::string& a, const std::string& b) { size_t p = s.find(a); if (p != std::string::npos) s.replace(p, a.size(), b); };
    replace("#version 330 core\n", "#version 300 es\nprecision highp float; precision highp int; precision highp sampler2D; precision highp sampler2DArray;\n");
    replace("uniform mat4 uParts[64];", "uniform vec4 uParts[192];");
    replace("uParts[int(aPart + 0.5)]", "partMatrix(int(aPart + 0.5) * 3)");
    if (s.find("partMatrix(") != std::string::npos)
        replace("void main(){", "mat4 partMatrix(int i){ return transpose(mat4(uParts[i], uParts[i + 1], uParts[i + 2], vec4(0.0, 0.0, 0.0, 1.0))); }\nvoid main(){");
    return s;
}

GLuint compile(GLenum type, const char* src, std::string& err) {
    GLuint s = gl::CreateShader(type);
    const std::string es = gl::es ? esSource(src) : std::string();
    if (gl::es) src = es.c_str();
    gl::ShaderSource(s, 1, &src, nullptr);
    gl::CompileShader(s);
    GLint ok = 0; gl::GetShaderiv(s, gl::COMPILE_STATUS, &ok);
    if (!ok) { char log[2048]; gl::GetShaderInfoLog(s, sizeof log, nullptr, log); err = log; return 0; }
    return s;
}

struct Vtx { float pos[3]; float uv[2]; float layer; uint8_t color[4]; float n[3]; float part; float mode; float stack; };

// two convex polygons projected to one plane: true if a separating axis exists (touching edges count as separated)
bool polysSeparated(const std::vector<std::array<double, 2>>& A, const std::vector<std::array<double, 2>>& B) {
    for (int pass = 0; pass < 2; pass++) {
        const auto& P = pass ? B : A;
        for (size_t k = 0; k < P.size(); k++) {
            const auto& a = P[k]; const auto& b = P[(k + 1) % P.size()];
            double ax = -(b[1] - a[1]), ay = b[0] - a[0];
            double l = std::sqrt(ax * ax + ay * ay);
            if (l < 1e-9) continue;
            ax /= l; ay /= l;
            double a0 = 1e300, a1 = -1e300, b0 = 1e300, b1 = -1e300;
            for (auto& q : A) { double t = q[0] * ax + q[1] * ay; a0 = std::min(a0, t); a1 = std::max(a1, t); }
            for (auto& q : B) { double t = q[0] * ax + q[1] * ay; b0 = std::min(b0, t); b1 = std::max(b1, t); }
            if (a1 <= b0 + 1.0 || b1 <= a0 + 1.0) return true;   // gap or only touching (1 model unit)
        }
    }
    return false;
}

// Painter's order within a model: for every polygon, 1 + the highest stack of an earlier polygon that lies in the same
// plane, faces the same way and overlaps it (2D separating-axis test in that plane; touching edges do not count), 0 if
// there is none. A polygon overlapped by one facing the other way is one side of a double-sided face (e.g. a dozer
// blade: striped texture in front, flat colour behind): +100, drawn only from its front (the original's BSP does not
// draw back faces; the port draws everything else double-sided).
std::vector<float> coplanarStacks(const Model& m) {
    const size_t n = m.polys.size();
    std::vector<float> stack(n, 0.f);
    std::vector<bool> twin(n, false);
    struct Info { double nx, ny, nz, d; int axis; std::vector<std::array<double, 2>> pts; std::vector<std::array<double, 3>> v3; bool ok; };
    std::vector<Info> inf(n);
    for (size_t i = 0; i < n; i++) {
        const Polygon& p = m.polys[i];
        Info& f = inf[i]; f.ok = false;
        if (p.idx.size() < 3) continue;
        auto V = [&](size_t k) { const int32_t* v = &m.verts[size_t(p.idx[k]) * 3]; return std::array<double, 3>{double(v[0]), double(v[1]), double(v[2])}; };
        // Newell normal (robust for slightly bent n-gons)
        double nx = 0, ny = 0, nz = 0;
        for (size_t k = 0; k < p.idx.size(); k++) {
            auto a = V(k), b = V((k + 1) % p.idx.size());
            nx += (a[1] - b[1]) * (a[2] + b[2]); ny += (a[2] - b[2]) * (a[0] + b[0]); nz += (a[0] - b[0]) * (a[1] + b[1]);
        }
        double l = std::sqrt(nx * nx + ny * ny + nz * nz);
        if (l < 1e-9) continue;
        nx /= l; ny /= l; nz /= l;
        auto a0 = V(0);
        f.nx = nx; f.ny = ny; f.nz = nz; f.d = nx * a0[0] + ny * a0[1] + nz * a0[2];
        f.axis = std::fabs(nx) > std::fabs(ny) ? (std::fabs(nx) > std::fabs(nz) ? 0 : 2) : (std::fabs(ny) > std::fabs(nz) ? 1 : 2);
        for (size_t k = 0; k < p.idx.size(); k++) {
            auto v = V(k);
            f.v3.push_back(v);
            f.pts.push_back(f.axis == 0 ? std::array<double, 2>{v[1], v[2]} : f.axis == 1 ? std::array<double, 2>{v[0], v[2]} : std::array<double, 2>{v[0], v[1]});
        }
        f.ok = true;
    }
    auto separated = polysSeparated;
    for (size_t i = 0; i < n; i++) {
        if (!inf[i].ok) continue;
        for (size_t j = 0; j < i; j++) {
            if (!inf[j].ok || inf[j].axis != inf[i].axis) continue;
            const double dot = inf[i].nx * inf[j].nx + inf[i].ny * inf[j].ny + inf[i].nz * inf[j].nz;
            if (std::fabs(dot) < 0.999) continue;
            // same plane = every vertex of both polygons within a few model units of the other's plane (a plain d
            // comparison breaks for slightly tilted faces, e.g. the church tower's window panes)
            double dev = 0;
            for (int s = 0; s < 2; s++) {
                const Info& A = s ? inf[j] : inf[i]; const Info& B = s ? inf[i] : inf[j];
                for (const auto& q : A.v3) dev = std::max(dev, std::fabs(B.nx * q[0] + B.ny * q[1] + B.nz * q[2] - B.d));
            }
            if (dev > 8.0) continue;
            if (separated(inf[i].pts, inf[j].pts)) continue;
            if (dot < 0) { twin[i] = twin[j] = true; continue; }   // the two sides of one double-sided face
            if (stack[j] + 1.f > stack[i]) stack[i] = std::min(8.f, stack[j] + 1.f);
        }
    }
    for (size_t i = 0; i < n; i++) if (twin[i]) stack[i] += 100.f;
    return stack;
}

void color565(uint16_t c, uint8_t* out) {
    out[0] = uint8_t(((c >> 11) & 31) * 255 / 31);
    out[1] = uint8_t(((c >> 5) & 63) * 255 / 63);
    out[2] = uint8_t((c & 31) * 255 / 31);
    out[3] = 255;
}
}

Renderer::~Renderer() {
    if (!prog_) return;
    for (GLuint t : fontTex_) gl::DeleteTextures(1, &t);
    GLuint tex[2] = {spriteTex_, texArray_}; gl::DeleteTextures(2, tex);
    GLuint bufs[3] = {vbo_, spriteVbo_, hudVbo_}; gl::DeleteBuffers(3, bufs);
    GLuint vaos[3] = {vao_, spriteVao_, hudVao_}; gl::DeleteVertexArrays(3, vaos);
    gl::DeleteProgram(prog_); gl::DeleteProgram(spriteProg_); gl::DeleteProgram(hudProg_);
}

bool Renderer::init(std::string& err) {
    GLuint vs = compile(gl::VERTEX_SHADER, kVS, err); if (!vs) return false;
    GLuint fs = compile(gl::FRAGMENT_SHADER, kFS, err); if (!fs) return false;
    prog_ = gl::CreateProgram();
    gl::AttachShader(prog_, vs); gl::AttachShader(prog_, fs); gl::LinkProgram(prog_);
    GLint ok = 0; gl::GetProgramiv(prog_, gl::LINK_STATUS, &ok);
    if (!ok) { char log[2048]; gl::GetProgramInfoLog(prog_, sizeof log, nullptr, log); err = log; return false; }
    uVP_ = gl::GetUniformLocation(prog_, "uVP"); uParts_ = gl::GetUniformLocation(prog_, "uParts");
    uModel_ = gl::GetUniformLocation(prog_, "uModel");
    uEye_ = gl::GetUniformLocation(prog_, "uEye"); uSun_ = gl::GetUniformLocation(prog_, "uSun");
    uLit_ = gl::GetUniformLocation(prog_, "uLit");
    uScroll_ = gl::GetUniformLocation(prog_, "uScroll");
    uLand_ = gl::GetUniformLocation(prog_, "uLand");
    uSkyFog_ = gl::GetUniformLocation(prog_, "uSkyFog");
    uWater_ = gl::GetUniformLocation(prog_, "uWater");
    uWaterN_ = gl::GetUniformLocation(prog_, "uWaterN");
    uWaterL_ = gl::GetUniformLocation(prog_, "uWaterL");
    uFog_ = gl::GetUniformLocation(prog_, "uFog"); uFogColor_ = gl::GetUniformLocation(prog_, "uFogColor"); uTex_ = gl::GetUniformLocation(prog_, "uTex");
    gl::GenVertexArrays(1, &vao_);
    gl::GenBuffers(1, &vbo_);

    auto link = [&](const char* vsrc, const char* fsrc, GLuint& out) {
        GLuint a = compile(gl::VERTEX_SHADER, vsrc, err); if (!a) return false;
        GLuint b = compile(gl::FRAGMENT_SHADER, fsrc, err); if (!b) return false;
        out = gl::CreateProgram(); gl::AttachShader(out, a); gl::AttachShader(out, b); gl::LinkProgram(out);
        GLint lk = 0; gl::GetProgramiv(out, gl::LINK_STATUS, &lk);
        if (!lk) { char log[2048]; gl::GetProgramInfoLog(out, sizeof log, nullptr, log); err = log; return false; }
        return true;
    };
    if (!link(kSpriteVS, kSpriteFS, spriteProg_) || !link(kHudVS, kHudFS, hudProg_)) return false;
    suVP_ = gl::GetUniformLocation(spriteProg_, "uVP"); suTex_ = gl::GetUniformLocation(spriteProg_, "uTex");
    suEye_ = gl::GetUniformLocation(spriteProg_, "uEye"); suFog_ = gl::GetUniformLocation(spriteProg_, "uFog");
    gl::GenVertexArrays(1, &spriteVao_); gl::GenBuffers(1, &spriteVbo_);
    gl::BindVertexArray(spriteVao_); gl::BindBuffer(gl::ARRAY_BUFFER, spriteVbo_);
    gl::EnableVertexAttribArray(0); gl::VertexAttribPointer(0, 3, gl::FLOAT, 0, 28, (void*)0);
    gl::EnableVertexAttribArray(1); gl::VertexAttribPointer(1, 3, gl::FLOAT, 0, 28, (void*)12);
    gl::EnableVertexAttribArray(2); gl::VertexAttribPointer(2, 1, gl::FLOAT, 0, 28, (void*)24);
    gl::GenVertexArrays(1, &hudVao_); gl::GenBuffers(1, &hudVbo_);
    gl::BindVertexArray(hudVao_); gl::BindBuffer(gl::ARRAY_BUFFER, hudVbo_);
    gl::EnableVertexAttribArray(0); gl::VertexAttribPointer(0, 2, gl::FLOAT, 0, 24, (void*)0);
    gl::EnableVertexAttribArray(1); gl::VertexAttribPointer(1, 4, gl::UNSIGNED_BYTE, 1, 24, (void*)8);
    gl::EnableVertexAttribArray(2); gl::VertexAttribPointer(2, 3, gl::FLOAT, 0, 24, (void*)12);
    huTex_ = gl::GetUniformLocation(hudProg_, "uTex");
    gl::BindVertexArray(0);
    return true;
}

void Renderer::uploadSprites(const SpriteLib& sp) {
    gl::GenTextures(1, &spriteTex_);
    gl::BindTexture(gl::TEXTURE_2D_ARRAY, spriteTex_);
    gl::PixelStorei(gl::UNPACK_ALIGNMENT, 1);
    int n = std::max(1, sp.layers());
    gl::TexImage3D(gl::TEXTURE_2D_ARRAY, 0, GLint(gl::RGBA8), SpriteLib::kSize, SpriteLib::kSize, n, 0, gl::RGBA, gl::UNSIGNED_BYTE,
                   sp.layers() ? sp.rgba().data() : nullptr);
    gl::GenerateMipmap(gl::TEXTURE_2D_ARRAY);
    gl::TexParameteri(gl::TEXTURE_2D_ARRAY, gl::TEXTURE_MIN_FILTER, GLint(gl::LINEAR_MIPMAP_LINEAR));
    gl::TexParameteri(gl::TEXTURE_2D_ARRAY, gl::TEXTURE_MAG_FILTER, GLint(gl::LINEAR));
    gl::TexParameteri(gl::TEXTURE_2D_ARRAY, gl::TEXTURE_WRAP_S, GLint(gl::CLAMP_TO_EDGE));
    gl::TexParameteri(gl::TEXTURE_2D_ARRAY, gl::TEXTURE_WRAP_T, GLint(gl::CLAMP_TO_EDGE));
}

int Renderer::uploadFont(const uint8_t* rgba, int w, int h, int replace) {
    GLuint t = 0;
    const bool reuse = replace >= 0 && size_t(replace) < fontTex_.size();
    if (reuse) t = fontTex_[size_t(replace)]; else gl::GenTextures(1, &t);
    gl::BindTexture(gl::TEXTURE_2D, t);
    gl::PixelStorei(gl::UNPACK_ALIGNMENT, 1);
    gl::TexImage2D(gl::TEXTURE_2D, 0, GLint(gl::RGBA8), w, h, 0, gl::RGBA, gl::UNSIGNED_BYTE, rgba);
    gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_MIN_FILTER, GLint(gl::NEAREST));
    gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_MAG_FILTER, GLint(gl::NEAREST));
    gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_WRAP_S, GLint(gl::CLAMP_TO_EDGE));
    gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_WRAP_T, GLint(gl::CLAMP_TO_EDGE));
    if (reuse) {   // the port's own texts (osd.cpp): smooth, they are drawn at their own size
        gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_MIN_FILTER, GLint(gl::LINEAR));
        gl::TexParameteri(gl::TEXTURE_2D, gl::TEXTURE_MAG_FILTER, GLint(gl::LINEAR));
        return replace;
    }
    fontTex_.push_back(t);
    return int(fontTex_.size()) - 1;
}

void Renderer::drawHud(const std::vector<HudQuad>& quads, int w, int h) {
    if (quads.empty()) return;
    gl::Viewport(0, 0, w, h);
    struct V { float x, y; uint8_t c[4]; float u, v, t; };
    std::vector<V> vb;
    vb.reserve(quads.size() * 6);
    for (const auto& q : quads) {
        float x0 = q.x0 / float(w) * 2 - 1, x1 = q.x1 / float(w) * 2 - 1;
        float y0 = 1 - q.y0 / float(h) * 2, y1 = 1 - q.y1 / float(h) * 2;
        float tt = q.font >= 0 ? 1.f : 0.f;
        V a{x0, y0, {}, q.u0, q.v0, tt}, b{x1, y0, {}, q.u1, q.v0, tt}, c{x1, y1, {}, q.u1, q.v1, tt}, d{x0, y1, {}, q.u0, q.v1, tt};
        for (V* v : {&a, &b, &c, &d}) std::copy(q.rgba, q.rgba + 4, v->c);
        vb.insert(vb.end(), {a, b, c, a, c, d});
    }
    gl::Disable(gl::DEPTH_TEST);
    gl::Enable(gl::BLEND);
    gl::BlendFunc(gl::SRC_ALPHA, gl::ONE_MINUS_SRC_ALPHA);
    gl::UseProgram(hudProg_);
    gl::Uniform1i(huTex_, 0);
    gl::ActiveTexture(gl::TEXTURE0);
    gl::BindVertexArray(hudVao_);
    gl::BindBuffer(gl::ARRAY_BUFFER, hudVbo_);
    gl::BufferData(gl::ARRAY_BUFFER, GLsizeiptr(vb.size() * sizeof(V)), vb.data(), gl::STREAM_DRAW);
    // draw in runs of the same font texture, keeping the submission order
    size_t start = 0;
    while (start < quads.size()) {
        int f = quads[start].font;
        size_t end = start;
        while (end < quads.size() && (quads[end].font == f || (f < 0 && quads[end].font < 0))) end++;
        if (f >= 0 && size_t(f) < fontTex_.size()) gl::BindTexture(gl::TEXTURE_2D, fontTex_[size_t(f)]);
        gl::DrawArrays(gl::TRIANGLES, GLint(start * 6), GLsizei((end - start) * 6));
        start = end;
    }
    gl::Disable(gl::BLEND);
    gl::Enable(gl::DEPTH_TEST);
}

void Renderer::uploadTextures(const TextureLib& tex, const GameFS* fs, bool hdOn) {
    const auto& pages = tex.pages();
    texLayers_ = int(pages.size());
    const GameFS* hd = fs && hdOn ? fs : nullptr;
    const int size = hd ? 512 : 256;
    gl::GenTextures(1, &texArray_);
    gl::BindTexture(gl::TEXTURE_2D_ARRAY, texArray_);
    gl::PixelStorei(gl::UNPACK_ALIGNMENT, 1);
    gl::TexImage3D(gl::TEXTURE_2D_ARRAY, 0, GLint(gl::RGBA8), size, size, std::max(texLayers_, 1), 0, gl::RGBA, gl::UNSIGNED_BYTE, nullptr);
    std::vector<uint8_t> rgba;
    int packed = 0;
    layerTeal.assign(pages.size(), 0.f);
    tealMask.assign(pages.size(), std::vector<uint8_t>());
    for (size_t i = 0; i < pages.size(); i++) {
        if (pages[i].width != 256 || pages[i].height != 256) continue;
        bool fromPack = false;
        if (hd) { hdPage(*hd, pages[i], size, rgba, fromPack); packed += fromPack; }
        else rgb565ToRgba(pages[i].rgb565, rgba, true);
        gl::TexSubImage3D(gl::TEXTURE_2D_ARRAY, 0, 0, 0, GLint(i), size, size, 1, gl::RGBA, gl::UNSIGNED_BYTE, rgba.data());
        if (const char* dl = std::getenv("XA_DUMPLAYER")) {   // testing: XA_DUMPLAYER=65,75 writes those pages as layerNN.ppm (current folder)
            for (const char* q = dl; *q;) { if (std::atoi(q) == int(i)) { char fn[32]; std::snprintf(fn, sizeof fn, "layer%zu.ppm", i); if (FILE* f = std::fopen(fn, "wb")) {
                std::fprintf(f, "P6 %d %d 255 ", size, size); for (size_t k = 0; k < rgba.size(); k += 4) std::fwrite(&rgba[k], 1, 3, f); std::fclose(f); } }
                while (*q && *q != ',') q++; if (*q) q++; }
        }
        {   // water-coloured texels (same test as the water shader): blue clearly above red, green not dark
            size_t n = 0, tot = rgba.size() / 4;
            for (size_t k = 0; k < tot; k++) { int rr = rgba[k * 4], gg = rgba[k * 4 + 1], bb = rgba[k * 4 + 2]; if (gg > 30 && bb * 10 > rr * 13 && bb * 2 > gg) n++; }
            layerTeal[i] = tot ? float(n) / float(tot) : 0.f;
            const int side = size;   // rgba is size x size
            tealMask[i].assign(64 * 64, 0);
            const int bs = side / 64;
            for (int by = 0; by < 64; by++) for (int bx = 0; bx < 64; bx++) {
                int c = 0;
                for (int yy = 0; yy < bs; yy++) for (int xx = 0; xx < bs; xx++) {
                    size_t k = size_t((by * bs + yy) * side + bx * bs + xx) * 4; int rr = rgba[k], gg = rgba[k + 1], bb = rgba[k + 2];
                    if (gg > 30 && bb * 10 > rr * 13 && bb * 2 > gg) c++;
                }
                tealMask[i][size_t(by * 64 + bx)] = uint8_t(255 * c / (bs * bs));
            }
        }
    }
    if (hd) std::printf("HD textures: %d of %zu pages from HDTEX\n", packed, pages.size());
    gl::GenerateMipmap(gl::TEXTURE_2D_ARRAY);
    {   // anisotropic filtering (EXT_texture_filter_anisotropic / GL 4.6): sharper ground at grazing angles
        float maxA = 0; gl::GetFloatv(0x84FF, &maxA);
        if (maxA > 1.f) gl::TexParameterf(gl::TEXTURE_2D_ARRAY, 0x84FE, std::min(16.f, maxA));
        while (gl::GetError() != 0) {}
    }
    gl::TexParameteri(gl::TEXTURE_2D_ARRAY, gl::TEXTURE_MIN_FILTER, GLint(gl::LINEAR_MIPMAP_LINEAR));
    gl::TexParameteri(gl::TEXTURE_2D_ARRAY, gl::TEXTURE_MAG_FILTER, GLint(gl::LINEAR));
    gl::TexParameteri(gl::TEXTURE_2D_ARRAY, gl::TEXTURE_WRAP_S, GLint(gl::CLAMP_TO_EDGE));
    gl::TexParameteri(gl::TEXTURE_2D_ARRAY, gl::TEXTURE_WRAP_T, GLint(gl::CLAMP_TO_EDGE));
}

void Renderer::uploadModels(const ModelLib& lib) {
    std::vector<Vtx> vb;
    ranges_.clear(); polyVtx_.clear(); polyStack_.clear();
    std::vector<Vtx> trans, ground;
    for (const Model& m : lib.models()) {
        Range r; r.first = int(vb.size());
        std::vector<std::array<int, 3>> pv(m.polys.size(), {-1, 0, 0});   // array (0 vb, 1 ground, 2 trans), start, count
        trans.clear(); ground.clear();
        int32_t minZ = INT32_MAX, maxZ = INT32_MIN;
        for (size_t k = 2; k < m.verts.size(); k += 3) { minZ = std::min(minZ, m.verts[k]); maxZ = std::max(maxZ, m.verts[k]); }
        const std::vector<float> stacks = coplanarStacks(m);
        if (const char* sd = std::getenv("XA_STACKDBG"); sd && m.name.find(sd) != std::string::npos)
            for (size_t pi = 0; pi < m.polys.size(); pi++) {
                const Polygon& q = m.polys[pi];
                std::printf("stack %s poly %zu kind %d tex %d stack %.0f verts", m.name.c_str(), pi, int(q.kind), int(q.texture), stacks[pi]);
                for (auto vi : q.idx) std::printf(" (%d %d %d)", m.verts[size_t(vi) * 3], m.verts[size_t(vi) * 3 + 1], m.verts[size_t(vi) * 3 + 2]);
                std::printf("\n");
            }
        for (size_t pi = 0; pi < m.polys.size(); pi++) {
            const Polygon& p = m.polys[pi];
            if (isInvisible(p)) continue;
            const Blend blend = polygonBlend(p);
            // a building's painted ground shadow: untextured, flat, at the lowest z of a model that rises above it
            bool onGround = blend == Blend::Opaque && p.kind != Polygon::Textured && maxZ > minZ;
            for (size_t k = 0; onGround && k < p.idx.size(); k++)
                if (m.verts[size_t(p.idx[k]) * 3 + 2] != minZ) onGround = false;
            auto P = [&](size_t k) {
                const int32_t* v = &m.verts[size_t(p.idx[k]) * 3];
                return Vec3{float(v[0]) * unitScale, float(v[1]) * unitScale, float(v[2]) * unitScale};
            };
            Vec3 n = normalize(cross(P(1) - P(0), P(2) - P(0)));
            {   std::vector<Vtx>& dst = onGround ? ground : blend == Blend::Opaque || blend == Blend::ColorKey ? vb : trans;
                pv[pi] = {&dst == &vb ? 0 : &dst == &ground ? 1 : 2, int(dst.size()), int(3 * (p.idx.size() - 2))}; }
            for (size_t k = 1; k + 1 < p.idx.size(); k++) {
                const size_t tri[3] = {0, k, k + 1};
                for (size_t t : tri) {
                    Vtx v{};
                    Vec3 pos = P(t);
                    v.pos[0] = pos.x; v.pos[1] = pos.y; v.pos[2] = pos.z;
                    v.n[0] = n.x; v.n[1] = n.y; v.n[2] = n.z;
                    size_t vi = p.idx[t];
                    v.part = vi < m.vertexPart.size() ? float(std::min<int>(m.vertexPart[vi], kMaxParts - 1)) : 0.f;
                    v.mode = onGround ? 5.f : float(int(blend));
                    v.stack = stacks[pi];
                    if (p.kind == Polygon::Textured && int(p.texture) < texLayers_) {
                        v.uv[0] = p.u[t] / 32768.0f; v.uv[1] = p.v[t] / 32768.0f; v.layer = float(p.texture);
                        v.color[0] = v.color[1] = v.color[2] = v.color[3] = 255;
                    } else if (p.kind == Polygon::Gouraud) {
                        v.layer = -1;
                        uint8_t s = uint8_t(std::min(255, 64 + (p.shade[t] >> 7)));
                        v.color[0] = v.color[1] = v.color[2] = s; v.color[3] = 255;
                    } else {
                        v.layer = -1; color565(p.color, v.color);
                    }
                    (onGround ? ground : blend == Blend::Opaque || blend == Blend::ColorKey ? vb : trans).push_back(v);
                }
            }
        }
        r.opaque = int(vb.size()) - r.first;
        vb.insert(vb.end(), ground.begin(), ground.end());
        r.ground = int(ground.size());
        vb.insert(vb.end(), trans.begin(), trans.end());
        r.transparent = int(trans.size());
        ranges_.push_back(r);
        auto& fv = polyVtx_.emplace_back(m.polys.size(), std::array<int, 2>{-1, 0});
        for (size_t pi = 0; pi < pv.size(); pi++) if (pv[pi][0] >= 0)
            fv[pi] = {pv[pi][1] + (pv[pi][0] == 0 ? 0 : pv[pi][0] == 1 ? r.first + r.opaque : r.first + r.opaque + r.ground), pv[pi][2]};
        polyStack_.push_back(stacks);
    }
    gl::BindVertexArray(vao_);
    gl::BindBuffer(gl::ARRAY_BUFFER, vbo_);
    gl::BufferData(gl::ARRAY_BUFFER, GLsizeiptr(vb.size() * sizeof(Vtx)), vb.data(), gl::STATIC_DRAW);
    const GLsizei st = sizeof(Vtx);
    gl::EnableVertexAttribArray(0); gl::VertexAttribPointer(0, 3, gl::FLOAT, 0, st, (void*)offsetof(Vtx, pos));
    gl::EnableVertexAttribArray(1); gl::VertexAttribPointer(1, 2, gl::FLOAT, 0, st, (void*)offsetof(Vtx, uv));
    gl::EnableVertexAttribArray(2); gl::VertexAttribPointer(2, 1, gl::FLOAT, 0, st, (void*)offsetof(Vtx, layer));
    gl::EnableVertexAttribArray(3); gl::VertexAttribPointer(3, 4, gl::UNSIGNED_BYTE, 1, st, (void*)offsetof(Vtx, color));
    gl::EnableVertexAttribArray(4); gl::VertexAttribPointer(4, 3, gl::FLOAT, 0, st, (void*)offsetof(Vtx, n));
    gl::EnableVertexAttribArray(5); gl::VertexAttribPointer(5, 1, gl::FLOAT, 0, st, (void*)offsetof(Vtx, part));
    gl::EnableVertexAttribArray(6); gl::VertexAttribPointer(6, 1, gl::FLOAT, 0, st, (void*)offsetof(Vtx, mode));
    gl::EnableVertexAttribArray(7); gl::VertexAttribPointer(7, 1, gl::FLOAT, 0, st, (void*)offsetof(Vtx, stack));
    lib_ = &lib;
}

void Renderer::setWorld(const World& world, const ModelLib& lib, const TypeDB& types) {
    instances_.clear();
    types_ = &types;
    const auto& objs = world.objects();
    for (size_t i = 0; i < objs.size(); i++) {
        const WorldObject& o = objs[i];
        if (o.proto >= lib.models().size()) continue;
        Instance in;
        in.model = int(o.proto);
        in.objClass = int(o.objClass);
        in.pos = {o.pos[0] * unitScale, o.pos[1] * unitScale, o.pos[2] * unitScale};
        in.radius = float(o.radius) * unitScale;
        in.rot = worldObjectRotation(o.angle);
        in.set = o.set;
        in.worldIndex = int(i);
        instances_.push_back(in);
    }
    markCrossModelTwins();
}

// A double-sided face can also be split between two placed models: L2 M5 hangar wall, textured front in one building
// segment (L2GEFROT.007), flat dark back in the next one (L2GEFROT.003), 1 mm apart. Drawn double-sided they z-fight
// (flickering dark triangles). Like the in-model pairs of coplanarStacks: coplanar, facing opposite ways and overlapping
// -> both get +100 and are drawn only from their front. Instances are taken at their load position.
void Renderer::markCrossModelTwins() {
    if (!lib_) return;
    const auto& models = lib_->models();
    struct WP { int inst, model, poly, axis; double nx, ny, nz, d, lo[3], hi[3]; std::vector<std::array<double, 3>> v3; };
    std::vector<WP> all;
    for (size_t ii = 0; ii < instances_.size(); ii++) {
        const Instance& in = instances_[ii];
        if (in.model < 0 || size_t(in.model) >= models.size() || size_t(in.model) >= polyVtx_.size()) continue;
        const Model& m = models[size_t(in.model)]; const float* R = in.rot.m;
        const double px = double(in.pos.x) / unitScale, py = double(in.pos.y) / unitScale, pz = double(in.pos.z) / unitScale;
        for (size_t pi = 0; pi < m.polys.size(); pi++) {
            const Polygon& p = m.polys[pi];
            if (p.idx.size() < 3 || polyVtx_[size_t(in.model)][pi][0] < 0 || polyStack_[size_t(in.model)][pi] >= 99.5f) continue;
            WP w; w.inst = int(ii); w.model = in.model; w.poly = int(pi);
            for (int a = 0; a < 3; a++) { w.lo[a] = 1e300; w.hi[a] = -1e300; }
            for (auto vi : p.idx) {
                const int32_t* v = &m.verts[size_t(vi) * 3];
                std::array<double, 3> q{R[0] * v[0] + R[4] * v[1] + R[8] * v[2] + px, R[1] * v[0] + R[5] * v[1] + R[9] * v[2] + py,
                                        R[2] * v[0] + R[6] * v[1] + R[10] * v[2] + pz};
                for (int a = 0; a < 3; a++) { w.lo[a] = std::min(w.lo[a], q[a]); w.hi[a] = std::max(w.hi[a], q[a]); }
                w.v3.push_back(q);
            }
            double nx = 0, ny = 0, nz = 0;   // Newell normal
            for (size_t k = 0; k < w.v3.size(); k++) {
                const auto& a = w.v3[k]; const auto& b = w.v3[(k + 1) % w.v3.size()];
                nx += (a[1] - b[1]) * (a[2] + b[2]); ny += (a[2] - b[2]) * (a[0] + b[0]); nz += (a[0] - b[0]) * (a[1] + b[1]);
            }
            const double l = std::sqrt(nx * nx + ny * ny + nz * nz);
            if (l < 1e-9) continue;
            w.nx = nx / l; w.ny = ny / l; w.nz = nz / l;
            w.d = w.nx * w.v3[0][0] + w.ny * w.v3[0][1] + w.nz * w.v3[0][2];
            w.axis = std::fabs(w.nx) > std::fabs(w.ny) ? (std::fabs(w.nx) > std::fabs(w.nz) ? 0 : 2) : (std::fabs(w.ny) > std::fabs(w.nz) ? 1 : 2);
            all.push_back(std::move(w));
        }
    }
    // bucket by dominant axis and the plane offset along it (facing either way), compare neighbouring buckets
    auto key = [](const WP& w) { const double s = (w.axis == 0 ? w.nx : w.axis == 1 ? w.ny : w.nz) < 0 ? -1 : 1;
                                 return std::make_pair(w.axis, int64_t(std::floor(s * w.d / 64.0))); };
    std::vector<size_t> order(all.size());
    for (size_t i = 0; i < order.size(); i++) order[i] = i;
    std::sort(order.begin(), order.end(), [&](size_t a, size_t b) { return key(all[a]) < key(all[b]); });
    std::vector<std::vector<bool>> twin(models.size());
    int pairs = 0;
    for (size_t oi = 0; oi < order.size(); oi++) {
        const WP& A = all[order[oi]]; const auto ka = key(A);
        for (size_t oj = oi + 1; oj < order.size(); oj++) {
            const WP& B = all[order[oj]]; const auto kb = key(B);
            if (kb.first != ka.first || kb.second > ka.second + 1) break;
            if (A.inst == B.inst) continue;
            const double dt = A.nx * B.nx + A.ny * B.ny + A.nz * B.nz;
            if (dt > -0.999) continue;
            bool box = true;
            for (int a = 0; a < 3 && box; a++) box = A.lo[a] <= B.hi[a] + 8 && B.lo[a] <= A.hi[a] + 8;
            if (!box) continue;
            double dev = 0;
            for (const auto& q : A.v3) dev = std::max(dev, std::fabs(B.nx * q[0] + B.ny * q[1] + B.nz * q[2] - B.d));
            for (const auto& q : B.v3) dev = std::max(dev, std::fabs(A.nx * q[0] + A.ny * q[1] + A.nz * q[2] - A.d));
            if (dev > 8.0) continue;
            auto proj = [&](const WP& w) { std::vector<std::array<double, 2>> r;
                for (const auto& v : w.v3) r.push_back(A.axis == 0 ? std::array<double, 2>{v[1], v[2]} : A.axis == 1 ? std::array<double, 2>{v[0], v[2]} : std::array<double, 2>{v[0], v[1]});
                return r; };
            if (polysSeparated(proj(A), proj(B))) continue;
            for (const WP* w : {&A, &B}) {
                auto& t = twin[size_t(w->model)];
                if (t.empty()) t.assign(models[size_t(w->model)].polys.size(), false);
                t[size_t(w->poly)] = true;
            }
            pairs++;
        }
    }
    int marked = 0;
    gl::BindBuffer(gl::ARRAY_BUFFER, vbo_);
    for (size_t mi = 0; mi < twin.size(); mi++)
        for (size_t pi = 0; pi < twin[mi].size(); pi++) {
            if (!twin[mi][pi] || polyStack_[mi][pi] >= 99.5f) continue;
            const float st = polyStack_[mi][pi] += 100.f;
            const auto [first, count] = polyVtx_[mi][pi];
            for (int v = 0; v < count; v++)
                gl::BufferSubData(gl::ARRAY_BUFFER, GLintptr(size_t(first + v) * sizeof(Vtx) + offsetof(Vtx, stack)), sizeof(float), &st);
            marked++;
        }
    if (pairs) std::printf("renderer: %d double-sided faces split across models (%d polygons drawn front-only)\n", pairs, marked);
}

int Renderer::addInstance(int model, int objClass, Vec3 pos, float yawRad) {
    Instance in;
    in.model = model; in.objClass = objClass; in.pos = pos;
    in.radius = lib_ ? float(lib_->models()[size_t(model)].radius) * unitScale : 1.f;
    in.rot = Mat4::rotZ(yawRad);
    instances_.push_back(in);
    return int(instances_.size()) - 1;
}

Renderer::Instance* Renderer::instanceForWorldObject(int worldIndex) {
    for (auto& in : instances_) if (in.worldIndex == worldIndex) return &in;
    return nullptr;
}

void Renderer::uploadParts(const Item& it) {
    const Mat4* p = &partPool_[size_t(it.partOffset)];
    if (!gl::es) { gl::UniformMatrix4fv(uParts_, kMaxParts, 0, p->m); return; }
    float rows[kMaxParts * 12];              // only the model's own parts: uniforms are dear on a phone
    const int n = std::clamp(int(lib_->models()[size_t(it.geo)].parts.size()), 1, kMaxParts);
    for (int i = 0; i < n; i++) for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) rows[i * 12 + r * 4 + c] = p[i].m[c * 4 + r];
    gl::Uniform4fv(uParts_, n * 3, rows);
}

void Renderer::submit(const Item& it, bool transparent) {
    const Range& r = ranges_[size_t(it.geo)];
    int count = transparent ? r.transparent : r.opaque;
    if (!count) return;
    gl::UniformMatrix4fv(uModel_, 1, 0, it.xf.m);
    gl::Uniform1f(uScroll_, it.scroll);
    gl::Uniform1f(uLand_, it.land);
    uploadParts(it);
    gl::DrawArrays(gl::TRIANGLES, transparent ? r.first + r.opaque + r.ground : r.first, count);
}

void Renderer::submitGround(const Item& it) {
    const Range& r = ranges_[size_t(it.geo)];
    if (!r.ground) return;
    gl::UniformMatrix4fv(uModel_, 1, 0, it.xf.m);
    gl::Uniform1f(uScroll_, it.scroll);
    gl::Uniform1f(uLand_, it.land);
    uploadParts(it);
    gl::DrawArrays(gl::TRIANGLES, r.first + r.opaque, r.ground);
}

void Renderer::addItem(int model, const ObjectType* t, Vec3 pos, float radius, const Mat4& rot0, float rotorTicks, float animTicks, const Instance* inst,
                       Vec3 eye, float focal, const Mat4& camBasis, float timeSec) {
    const auto& models = lib_->models();
    Vec3 d = pos - eye;
    float dist = std::sqrt(dot(d, d));
    if (dist - radius > viewDistance) return;
    if (dot(d, camFwd_) < -radius - 1.f) return;            // behind the camera
    int mi = model;
    const Model* m = &models[size_t(mi)];
    if (!m->lods.empty()) {                                 // LOD selection by projected radius
        float px = radius / std::max(dist, 0.001f) * focal;
        size_t n = m->lods.size();
        size_t pick = px > lodPixels[0] ? 0 : (px > lodPixels[1] ? std::min<size_t>(1, n - 1) : n - 1);
        int li = m->lods[pick];
        if (li < 0 || size_t(li) >= models.size()) return;
        mi = li; m = &models[size_t(mi)];
    }
    int geo = m->aliasOf >= 0 && size_t(m->aliasOf) < models.size() ? m->aliasOf : mi;
    const Range& r = ranges_[size_t(geo)];
    if (!r.opaque && !r.ground && !r.transparent) return;
    Mat4 rot = rot0;
    if (t && !t->parts.empty() && t->parts[0].method == ObjectType::RotateLikeCamera) rot = camBasis;
    Item it;
    it.geo = geo;
    it.xf = Mat4::translate(pos) * rot;
    it.dist = dist;
    it.partOffset = int(partPool_.size());
    partPool_.resize(partPool_.size() + kMaxParts);
    PoseInput pin;
    pin.unitScale = unitScale;
    pin.ticks = animTicks >= 0 ? animTicks : timeSec * ticksPerSecond;
    pin.rotorTicks = animTicks >= 0 && rotorTicks < 0 ? animTicks : rotorTicks;
    pin.billboardLocal = rot.rotationTransposed() * camBasis;
    if (inst && inst->aim) { pin.aim = true; pin.aimYaw = inst->aimYaw; pin.aimPitch = inst->aimPitch; }
    if (inst && inst->nVars > 0) { pin.vars = inst->vars; pin.nVars = inst->nVars; }
    computePose(models[size_t(geo)], t, pin, &partPool_[size_t(it.partOffset)], kMaxParts);
    if (barrierAnim && t) {   // energy barriers: a slow vertical shimmer of the textured faces
        std::string b = t->behavior.substr(0, t->behavior.find('.'));
        for (char& c : b) c = char(std::toupper((unsigned char)c));
        // energy gates are also BLOCK_ENEMY types named ...SHLD... (L2 HANGAR UM-1: T-SHLD-04-1, model L2GESHLD)
        std::string nm = t->name + " " + models[size_t(model)].name;
        for (char& c : nm) c = char(std::toupper((unsigned char)c));
        if (b == "STATIC_SHIELD" || b == "SHIELD_ENEMY" || nm.find("SHLD") != std::string::npos || nm.find("SHIELD") != std::string::npos)
            it.scroll = timeSec;
    }
    if (seamBlend && t && t->behavior.compare(0, 6, "GROUND") == 0) it.land = 1;
    items_.push_back(it);
}

void Renderer::draw(const Mat4& proj, const Mat4& view, Vec3 eye, int w, int h, float timeSec,
                    const std::vector<Extra>* extras, const std::vector<Sprite>* sprites) {
    gl::Viewport(0, 0, w, h);
    if (vpW > 0) {                                  // briefing monitor: black around the picture
        gl::ClearColor(0, 0, 0, 1);
        gl::Clear(gl::COLOR_BUFFER_BIT | gl::DEPTH_BUFFER_BIT);
        gl::Viewport(vpX, vpY, vpW, vpH);
        gl::Enable(gl::SCISSOR_TEST);
        gl::Scissor(vpX, vpY, vpW, vpH);
    }
    gl::ClearColor(fogColor[0], fogColor[1], fogColor[2], 1);
    gl::Clear(gl::COLOR_BUFFER_BIT | gl::DEPTH_BUFFER_BIT);
    if (vpW > 0) gl::Disable(gl::SCISSOR_TEST);
    gl::Enable(gl::DEPTH_TEST);
    gl::DepthFunc(gl::LEQUAL);
    gl::Disable(gl::CULL_FACE);
    gl::UseProgram(prog_);
    gl::ActiveTexture(gl::TEXTURE0);
    gl::BindTexture(gl::TEXTURE_2D_ARRAY, texArray_);
    gl::Uniform1i(uTex_, 0);
    Vec3 sun = normalize({0.4f, 0.3f, 0.85f});
    gl::Uniform3f(uSun_, sun.x, sun.y, sun.z);
    gl::Uniform3f(uEye_, eye.x, eye.y, eye.z);
    gl::Uniform2f(uFog_, fogNear, fogFar);
    gl::Uniform3f(uFogColor_, fogColor[0], fogColor[1], fogColor[2]);
    gl::Uniform1f(uLit_, 1.f);
    gl::Uniform1f(uSkyFog_, 0.f);
    {   // water layers (rippling water, Enhanced): uWater < 0 = off
        float wl[32] = {}; int wn = 0;
        for (int l : waterLayers) if (wn < 32) wl[wn++] = float(l);
        gl::Uniform1f(uWater_, waterAnim && wn > 0 ? timeSec : -1.f);
        gl::Uniform1i(uWaterN_, wn);
        gl::Uniform1fv(uWaterL_, 32, wl);
    }
    gl::BindVertexArray(vao_);
    Mat4 vp = proj * view;
    gl::UniformMatrix4fv(uVP_, 1, 0, vp.m);

    const float focal = float(h) * 0.5f / std::tan(30.f * 3.14159265f / 180.f);
    const auto& models = lib_->models();
    // Sprite orientation: local X = camera right, local Y = towards the viewer, local Z = camera up.
    const Mat4 camBasis = Mat4::basis({view.m[0], view.m[4], view.m[8]}, {view.m[2], view.m[6], view.m[10]}, {view.m[1], view.m[5], view.m[9]});
    camFwd_ = {-view.m[2], -view.m[6], -view.m[10]};
    currentTicks = timeSec * ticksPerSecond;
    items_.clear();
    partPool_.clear();
    // Sky domes (SKY*.3DW, switched on by the area): centred on the camera, unfogged, behind everything.
    auto isSky = [](const std::string& s) { return s.size() >= 3 && (s[0] | 32) == 's' && (s[1] | 32) == 'k' && (s[2] | 32) == 'y'; };
    for (const Instance& in : instances_) {
        if (in.hidden || hiddenSets.count(in.set) || !isSky(in.set)) continue;
        const Model& m = models[size_t(in.model)];
        int mi = m.lods.empty() ? in.model : m.lods[0];
        int geo = models[size_t(mi)].aliasOf >= 0 ? models[size_t(mi)].aliasOf : mi;
        Item it; it.geo = geo; it.dist = 0; it.partOffset = int(partPool_.size());
        partPool_.resize(partPool_.size() + kMaxParts);
        float rad = std::max(1.f, float(models[size_t(geo)].radius) * unitScale);
        float sc = std::min(1.f, skyDistance / rad);
        it.xf = Mat4::translate({eye.x, eye.y, eye.z - skyDrop * sc}) * Mat4::scale(sc) * in.rot;
        PoseInput pin; pin.unitScale = unitScale; pin.ticks = timeSec * ticksPerSecond;
        computePose(models[size_t(geo)], nullptr, pin, &partPool_[size_t(it.partOffset)], kMaxParts);
        gl::Uniform2f(uFog_, 1e8f, 2e8f);
        gl::Uniform1f(uLit_, 0.f);
        gl::Uniform1f(uSkyFog_, skyHorizonFog ? 1.f : 0.f);
        gl::DepthMask(0);
        submit(it, false); submit(it, true);
        gl::DepthMask(1);
        gl::Uniform2f(uFog_, fogNear, fogFar);
        gl::Uniform1f(uSkyFog_, 0.f);
    }
    gl::Uniform1f(uLit_, 1.f);
    partPool_.clear();
    for (const Instance& in : instances_) {
        if (in.hidden || hiddenSets.count(in.set) || isSky(in.set)) continue;
        addItem(in.model, types_ ? types_->get(size_t(in.objClass)) : nullptr, in.pos, in.radius, in.rot, in.rotorTicks, in.animTicks, &in,
                eye, focal, camBasis, timeSec);
    }
    if (extras)
        for (const Extra& x : *extras) {
            if (x.model < 0 || size_t(x.model) >= models.size()) continue;
            addItem(x.model, types_ ? types_->get(size_t(x.objClass)) : nullptr, x.pos,
                    std::max(1.f, models[size_t(x.model)].radius * unitScale), x.rot, -1, -1, nullptr, eye, focal, camBasis, timeSec);
        }
    for (const Item& it : items_) submit(it, false);
    // Painted ground shadows of buildings lie in the terrain plane: same depth bias as the blob shadows below.
    gl::Enable(gl::POLYGON_OFFSET_FILL);
    gl::PolygonOffset(-2.f, -16.f);
    for (const Item& it : items_) submitGround(it);
    gl::Disable(gl::POLYGON_OFFSET_FILL);
    // Transparent pass: back to front, no depth writes.
    std::sort(items_.begin(), items_.end(), [](const Item& a, const Item& b) { return a.dist > b.dist; });
    gl::Enable(gl::BLEND);
    gl::BlendFunc(gl::ONE, gl::ONE_MINUS_SRC_ALPHA);
    gl::DepthMask(0);
    // Blob shadows and other ground-hugging polygons lie in the plane of the terrain: without a depth bias they z-fight
    // with it (flicker that changes with the camera). Pull the transparent pass slightly towards the camera.
    gl::Enable(gl::POLYGON_OFFSET_FILL);
    gl::PolygonOffset(-2.f, -16.f);
    for (const Item& it : items_) submit(it, true);
    gl::Disable(gl::POLYGON_OFFSET_FILL);
    if (sprites && !sprites->empty() && spriteTex_) {
        Vec3 right{view.m[0], view.m[4], view.m[8]}, up{view.m[1], view.m[5], view.m[9]};
        std::vector<float> vb;
        vb.reserve(sprites->size() * 42);
        for (const Sprite& sp : *sprites) {
            Vec3 rr = right * sp.size, uu = up * sp.size;
            Vec3 c[4] = {sp.pos - rr - uu, sp.pos + rr - uu, sp.pos + rr + uu, sp.pos - rr + uu};
            const float uv[4][2] = {{0, 1}, {1, 1}, {1, 0}, {0, 0}};
            for (int k : {0, 1, 2, 0, 2, 3})
                vb.insert(vb.end(), {c[k].x, c[k].y, c[k].z, uv[k][0], uv[k][1], float(sp.layer), sp.alpha});
        }
        gl::UseProgram(spriteProg_);
        gl::UniformMatrix4fv(suVP_, 1, 0, vp.m);
        gl::Uniform3f(suEye_, eye.x, eye.y, eye.z);
        gl::Uniform2f(suFog_, fogNear, fogFar);
        gl::BindTexture(gl::TEXTURE_2D_ARRAY, spriteTex_);
        gl::Uniform1i(suTex_, 0);
        gl::BindVertexArray(spriteVao_);
        gl::BindBuffer(gl::ARRAY_BUFFER, spriteVbo_);
        gl::BufferData(gl::ARRAY_BUFFER, GLsizeiptr(vb.size() * sizeof(float)), vb.data(), gl::STREAM_DRAW);
        gl::DrawArrays(gl::TRIANGLES, 0, GLsizei(vb.size() / 7));
        gl::BindVertexArray(vao_);
        gl::UseProgram(prog_);
    }
    gl::DepthMask(1);
    gl::Disable(gl::BLEND);
    drawnLastFrame = int(items_.size());
}

// Models drawn over the finished world in their own depth range (the cockpit): the depth buffer is cleared, so the world
// pass can use a far larger near plane (much finer depth steps: window panes a fraction of a unit in front of a wall no
// longer sink into it at a distance) while the cockpit still gets its tiny near plane.
void Renderer::drawOverlay(const Mat4& proj, const Mat4& view, Vec3 eye, int w, int h, float timeSec, const std::vector<Extra>& extras) {
    if (extras.empty()) return;
    gl::Viewport(0, 0, w, h);
    if (vpW > 0) gl::Viewport(vpX, vpY, vpW, vpH);
    gl::Clear(gl::DEPTH_BUFFER_BIT);
    gl::Enable(gl::DEPTH_TEST);
    gl::DepthFunc(gl::LEQUAL);
    gl::Disable(gl::CULL_FACE);
    gl::UseProgram(prog_);
    gl::ActiveTexture(gl::TEXTURE0);
    gl::BindTexture(gl::TEXTURE_2D_ARRAY, texArray_);
    gl::Uniform1i(uTex_, 0);
    gl::Uniform3f(uEye_, eye.x, eye.y, eye.z);
    gl::Uniform2f(uFog_, fogNear, fogFar);
    gl::Uniform3f(uFogColor_, fogColor[0], fogColor[1], fogColor[2]);
    gl::Uniform1f(uLit_, 1.f);
    gl::Uniform1f(uSkyFog_, 0.f);
    gl::Uniform1f(uWater_, -1.f); gl::Uniform1f(uLand_, 0.f);
    gl::BindVertexArray(vao_);
    Mat4 vp = proj * view;
    gl::UniformMatrix4fv(uVP_, 1, 0, vp.m);
    const float focal = float(h) * 0.5f / std::tan(30.f * 3.14159265f / 180.f);
    const auto& models = lib_->models();
    const Mat4 camBasis = Mat4::basis({view.m[0], view.m[4], view.m[8]}, {view.m[2], view.m[6], view.m[10]}, {view.m[1], view.m[5], view.m[9]});
    items_.clear();
    partPool_.clear();
    for (const Extra& x : extras) {
        if (x.model < 0 || size_t(x.model) >= models.size()) continue;
        addItem(x.model, types_ ? types_->get(size_t(x.objClass)) : nullptr, x.pos,
                std::max(1.f, models[size_t(x.model)].radius * unitScale), x.rot, -1, -1, nullptr, eye, focal, camBasis, timeSec);
    }
    for (const Item& it : items_) submit(it, false);
    std::sort(items_.begin(), items_.end(), [](const Item& a, const Item& b) { return a.dist > b.dist; });
    gl::Enable(gl::BLEND);
    gl::BlendFunc(gl::ONE, gl::ONE_MINUS_SRC_ALPHA);
    gl::DepthMask(0);
    for (const Item& it : items_) submit(it, true);
    gl::DepthMask(1);
    gl::Disable(gl::BLEND);
}

} // namespace xa
