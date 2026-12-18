#include "osd.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#elif defined(__ANDROID__)
#include <SDL.h>
#include <jni.h>
#endif

namespace xa::osd {

namespace {
struct Slot { std::string text; int px = 0, tex = -1, w = 0, h = 0; };
Slot g_fps, g_msg;
std::string g_message;
float g_left = 0;

// one line of text as 8-bit coverage, w x h
bool coverage(const std::string& utf8, int px, std::vector<uint8_t>& a, int& w, int& h) {
#ifdef _WIN32
    int n = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, nullptr, 0);
    std::wstring t(size_t(std::max(n, 1)), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, t.data(), n);
    t.resize(wcslen(t.c_str()));
    HDC dc = CreateCompatibleDC(nullptr);
    HFONT f = CreateFontW(-px, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY, 0, L"Segoe UI");
    HGDIOBJ of = SelectObject(dc, f);
    SIZE sz{};
    GetTextExtentPoint32W(dc, t.c_str(), int(t.size()), &sz);
    w = sz.cx + 8; h = sz.cy + 8;
    BITMAPINFO bi{};
    bi.bmiHeader = {sizeof bi.bmiHeader, w, -h, 1, 32, BI_RGB};
    uint32_t* bits = nullptr;
    HBITMAP bm = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&bits, nullptr, 0);
    bool ok = bm && bits;
    if (ok) {
        HGDIOBJ ob = SelectObject(dc, bm);
        std::memset(bits, 0, size_t(w) * h * 4);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(255, 255, 255));
        TextOutW(dc, 4, 4, t.c_str(), int(t.size()));
        GdiFlush();
        a.assign(size_t(w) * h, 0);
        for (size_t i = 0; i < a.size(); i++) a[i] = uint8_t(std::max({bits[i] & 255, bits[i] >> 8 & 255, bits[i] >> 16 & 255}));
        SelectObject(dc, ob);
        DeleteObject(bm);
    }
    SelectObject(dc, of);
    DeleteObject(f);
    DeleteDC(dc);
    return ok;
#elif defined(__ANDROID__)
    // GameActivity.renderText(String, int) -> int[] { w, h, ARGB ... } (white text on transparent)
    JNIEnv* env = static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());
    jobject act = static_cast<jobject>(SDL_AndroidGetActivity());
    if (!env || !act) return false;
    jclass c = env->GetObjectClass(act);
    jmethodID m = env->GetMethodID(c, "renderText", "(Ljava/lang/String;I)[I");
    bool ok = false;
    if (m) {
        jstring s = env->NewStringUTF(utf8.c_str());
        jintArray r = static_cast<jintArray>(env->CallObjectMethod(act, m, s, jint(px)));
        if (env->ExceptionCheck()) env->ExceptionClear();
        if (r && env->GetArrayLength(r) >= 2) {
            jint* p = env->GetIntArrayElements(r, nullptr);
            w = p[0]; h = p[1];
            if (w > 0 && h > 0 && env->GetArrayLength(r) >= 2 + w * h) {
                a.resize(size_t(w) * h);
                for (int i = 0; i < w * h; i++) a[size_t(i)] = uint8_t(uint32_t(p[2 + i]) >> 24);
                ok = true;
            }
            env->ReleaseIntArrayElements(r, p, JNI_ABORT);
        }
        if (r) env->DeleteLocalRef(r);
        env->DeleteLocalRef(s);
    }
    env->DeleteLocalRef(c);
    env->DeleteLocalRef(act);
    return ok;
#else
    (void)utf8; (void)px; (void)a; (void)w; (void)h;
    return false;
#endif
}

void upload(Renderer& r, Slot& s, const std::string& text, int px) {
    if (s.text == text && s.px == px && s.tex >= 0) return;
    std::vector<uint8_t> rgba;
    int w = 0, h = 0;
    if (!render(text, px, rgba, w, h)) { s.w = 0; return; }
    if (s.tex < 0) s.tex = r.uploadFont(rgba.data(), w, h);
    s.tex = r.uploadFont(rgba.data(), w, h, s.tex);   // (again: smooth filtering)
    s.text = text; s.px = px; s.w = w; s.h = h;
}

void quad(std::vector<Renderer::HudQuad>& q, const Slot& s, float x, float y, uint8_t alpha) {
    if (s.w <= 0 || s.tex < 0) return;
    Renderer::HudQuad h{x, y, x + float(s.w), y + float(s.h), {255, 255, 255, alpha}, s.tex, 0, 0, 1, 1};
    q.push_back(h);
}
} // namespace

bool render(const std::string& utf8, int px, std::vector<uint8_t>& rgba, int& w, int& h) {
    std::vector<uint8_t> a;
    if (!coverage(utf8, px, a, w, h)) return false;
    // a soft dark rim (dilated coverage) under the white letters, so they read on any picture
    rgba.assign(size_t(w) * h * 4, 0);
    const int R = std::max(1, px / 12);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            int rim = 0;
            for (int dy = -R; dy <= R; dy++)
                for (int dx = -R; dx <= R; dx++) {
                    int xx = x + dx, yy = y + dy;
                    if (xx >= 0 && yy >= 0 && xx < w && yy < h) rim = std::max(rim, int(a[size_t(yy) * w + xx]));
                }
            const float t = a[size_t(y) * w + x] / 255.f, o = std::max(t, rim / 255.f * 0.75f);
            uint8_t* p = &rgba[(size_t(y) * w + x) * 4];
            const uint8_t c = uint8_t(o > 0 ? 255.f * t / o : 0);
            p[0] = p[1] = p[2] = c; p[3] = uint8_t(o * 255.f);
        }
    return true;
}

void show(const std::string& utf8, float seconds) { g_message = utf8; g_left = seconds; }

void draw(Renderer& r, int winW, int winH, float dt, float fps) {
    std::vector<Renderer::HudQuad> q;
    const int px = std::clamp(winH / 30, 14, 48);
    if (fps >= 0) {
        char b[32];
        std::snprintf(b, sizeof b, "%.0f FPS", fps);
        upload(r, g_fps, b, px);
        quad(q, g_fps, float(winW - g_fps.w - px / 2), float(winH) * 0.17f, 235);   // below the HUD panel at the top right
    }
    if (g_left > 0) {
        upload(r, g_msg, g_message, px);
        const float a = std::min(1.f, g_left * 3.f);
        quad(q, g_msg, float(winW - g_msg.w) / 2.f, float(winH) * 0.12f, uint8_t(a * 240.f));
        g_left -= dt;
    }
    if (!q.empty()) r.drawHud(q, winW, winH);
}

} // namespace xa::osd
