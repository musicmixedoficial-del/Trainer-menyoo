// Drift Mode: tahan rem tangan = ban licin. Cara panggil native ngikutin LSPatrol.
#include <dlfcn.h>
#include <stdint.h>

#define EXPORT extern "C" __attribute__((visibility("default")))

typedef bool (*CallNative)(const char*, const uint64_t*, int, uint64_t*);
static CallNative g_call = nullptr;

static uint64_t A(int v)   { return (uint64_t)(int64_t)v; }
static uint64_t F(float v) { uint32_t b; __builtin_memcpy(&b, &v, 4); return b; }
static uint64_t S(const char* s) { return (uint64_t)(uintptr_t)s; }

template <typename... T>
static int native(const char* name, T... args) {
    const uint64_t in[] = { args..., 0 };
    uint64_t out[8] = {0};
    if (!g_call || !g_call(name, in, (int)sizeof...(args), out)) return 0;
    return (int)out[0];
}

static void text(const char* s, float x, float y) {
    native("SET_TEXT_FONT", A(0));
    native("SET_TEXT_SCALE", F(0.0f), F(0.4f));
    native("SET_TEXT_COLOUR", A(255), A(255), A(255), A(255));
    native("SET_TEXT_OUTLINE");
    native("BEGIN_TEXT_COMMAND_DISPLAY_TEXT", S("STRING"));
    native("ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME", S(s));
    native("END_TEXT_COMMAND_DISPLAY_TEXT", F(x), F(y), A(0));
}

static int g_car = 0, g_leftMs = 0, g_last = 0;
static bool g_slide = false;

static void grip(bool slide) {
    if (g_car && slide != g_slide) native("SET_VEHICLE_REDUCE_GRIP", A(g_car), A(slide));
    g_slide = slide;
}

EXPORT bool luvhub_plugin_init() {
    void* lib = dlopen("libshv_ext.so", RTLD_NOW);
    if (!lib) return false;
    g_call = (CallNative)dlsym(lib, "luvhub_call_native_name");
    g_car = g_leftMs = g_last = 0;
    g_slide = false;
    return g_call != nullptr;
}

EXPORT void luvhub_plugin_tick() {
    if (!g_call) return;
    int now = native("GET_GAME_TIMER");
    int dt = g_last ? now - g_last : 0;
    g_last = now;
    if (dt < 0 || dt > 250) dt = 0;

    int me = native("PLAYER_PED_ID");
    int car = (native("IS_PED_IN_ANY_VEHICLE", A(me), A(0)) & 0xff)
                  ? native("GET_VEHICLE_PED_IS_IN", A(me), A(0)) : 0;
    if (car != g_car) { grip(false); g_car = car; g_leftMs = 0; }
    if (!car) return;

    if (native("IS_CONTROL_PRESSED", A(0), A(76)) & 0xff) g_leftMs = 1500;  // 76 = rem tangan
    else if (g_leftMs > 0) g_leftMs -= dt;
    grip(g_leftMs > 0);
    if (g_slide) text("DRIFT!", 0.47f, 0.18f);
}

EXPORT void luvhub_plugin_unload() {
    grip(false);
    g_call = nullptr;
}
