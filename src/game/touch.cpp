#include "touch.h"
#include <string>
#include <vector>
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#if defined(__ANDROID__)
#include <jni.h>
#endif

namespace xa {
namespace touch {

namespace {
// written by the UI thread, read by the game's
std::atomic<float> g_axis[SCount];
std::atomic<bool> g_held[CControlCount];
int g_mode = -1;
constexpr int kPressed = 0x0A55;             // SDL_USEREVENT code; data1 = the control

#if defined(__ANDROID__)
void callActivity(const char* method, const char* sig, int a, int b) {
    JNIEnv* env = static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());
    jobject act = static_cast<jobject>(SDL_AndroidGetActivity());
    if (!env || !act) return;
    jclass cls = env->GetObjectClass(act);
    if (jmethodID m = env->GetMethodID(cls, method, sig)) {
        if (sig[2] == 'I') env->CallVoidMethod(act, m, jint(a), jint(b)); else env->CallVoidMethod(act, m, jint(a));
    }
    if (env->ExceptionCheck()) env->ExceptionClear();
    env->DeleteLocalRef(cls); env->DeleteLocalRef(act);
}
#endif
}

void show(int mode) {
    if (mode == g_mode) return;
    g_mode = mode;
#if defined(__ANDROID__)
    callActivity("showControls", "(I)V", mode, 0);
#endif
}

float axis(StickFn f) {
    static const char* test = std::getenv("XA_TOUCH");
    if (test) {
        float a[SCount] = {0, 0, 0, 0};
        std::sscanf(test, "%f,%f,%f,%f", &a[0], &a[1], &a[2], &a[3]);
        return a[f];
    }
    return std::clamp(g_axis[f].load(), -1.f, 1.f);
}

bool held(Control c) { return g_held[c].load(); }

bool pressed(Control c, const SDL_Event& e) {
    return e.type == SDL_USEREVENT && e.user.code == kPressed && int(intptr_t(e.user.data1)) == int(c);
}

void rumble(float strength, int ms) {
#if defined(__ANDROID__)
    if (strength > 0.02f && ms > 0) callActivity("rumble", "(II)V", std::clamp(int(strength * 255.f), 1, 255), ms);
#else
    (void)strength; (void)ms;
#endif
}

namespace {
SDL_mutex* g_lock = nullptr;
std::vector<std::pair<std::string, int>> g_settings;
bool g_menu = false;
}

static void queueSetting(const std::string& k, int v) {
    if (!g_lock) g_lock = SDL_CreateMutex();
    SDL_LockMutex(g_lock);
    g_settings.push_back({k, v});
    SDL_UnlockMutex(g_lock);
}

bool nextSetting(std::string& key, int& value) {
    if (!g_lock) return false;
    SDL_LockMutex(g_lock);
    const bool any = !g_settings.empty();
    if (any) { key = g_settings.front().first; value = g_settings.front().second; g_settings.erase(g_settings.begin()); if (key == "menu") g_menu = value != 0; }
    SDL_UnlockMutex(g_lock);
    return any;
}

bool menuOpen() { return g_menu; }

#if defined(__ANDROID__)
extern "C" JNIEXPORT void JNICALL Java_hu_openassault_android_GameActivity_nativeSetting(JNIEnv* env, jclass, jstring key, jint value) {
    const char* k = env->GetStringUTFChars(key, nullptr);
    queueSetting(k, int(value));
    env->ReleaseStringUTFChars(key, k);
}
extern "C" JNIEXPORT void JNICALL Java_hu_openassault_android_GameActivity_nativeSticks(JNIEnv*, jclass, jfloat f, jfloat t, jfloat d, jfloat h) {
    g_axis[SForward] = f; g_axis[STurn] = t; g_axis[SDrift] = d; g_axis[SHeight] = h;
}
extern "C" JNIEXPORT void JNICALL Java_hu_openassault_android_GameActivity_nativeButton(JNIEnv*, jclass, jint c, jboolean down) {
    if (c < 0 || c >= CControlCount) return;
    g_held[c] = down != JNI_FALSE;
    if (!down) return;
    SDL_Event e{}; e.type = SDL_USEREVENT; e.user.code = kPressed; e.user.data1 = reinterpret_cast<void*>(intptr_t(c));
    SDL_PushEvent(&e);
}
#endif

} // namespace touch
} // namespace xa
