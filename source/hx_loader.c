/* hx_loader.c -- loading Tom Clancy's H.A.W.X's one module, libhawx.so.
 *
 * The APK's lib/armeabi holds the game as one library (Irrlicht with gameswf
 * menus, Bullet, Gameloft Live: ARMv5TE, soft-float, OpenGL ES 1, STLport);
 * libigp.so (the "more games" screen) and libStormGLOFT.so (a hook library
 * for newer phones) are not loaded. Its imports (256: libc, libm, BSD
 * sockets and gl*) are all served by the shims; its only thread is the
 * network's.
 *
 * Its natives are exported by name (Java_com_gameloft_..._GameRenderer_
 * nativeInit and so on) and are looked up once into g_n. MIT. */
#include <stdio.h>
#include <string.h>
#include <switch.h>

#include "hx.h"
#include "codespace.h"
#include "config.h"
#include "dcr_path.h"
#include "error.h"
#include "imports.h"
#include "so_util.h"
#include "util.h"

static so_module g_mod;
HxNatives g_n;

#define P "Java_com_gameloft_android_GAND_GloftHAWX_Hawx_"

static const struct {
  const char *sym;
  size_t off;
  int required;
} k_natives[] = {
#define NAT(s, f, req) {P s, offsetof(HxNatives, f), req}
    NAT("GameRenderer_nativeInit", RendererInit, 1),
    NAT("GameRenderer_nativeResize", RendererResize, 0),
    NAT("GameRenderer_nativeRender", RendererRender, 1),
    NAT("GameRenderer_nativeDone", RendererDone, 0),
    NAT("GameGLSurfaceView_nativeOnTouch", Touch, 1),
    NAT("GameGLSurfaceView_nativePause", ViewPause, 0),
    NAT("GameGLSurfaceView_nativeResume", ViewResume, 0),
    NAT("Hawx_nativeInit", GameInit, 1),
    NAT("Hawx_nativeOnKeyDown", KeyDown, 0),
    NAT("Hawx_nativeOnKeyUp", KeyUp, 0),
    NAT("Hawx_nativeCanInterrupt", CanInterrupt, 0),
    NAT("Hawx_nativeAccelerator", Accelerator, 0),
    NAT("Hawx_nativeOrientation", Orientation, 0),
    NAT("GLMediaPlayer_nativeInit", MediaInit, 0),
    NAT("GLMediaPlayer_nativeGetTotalSounds", MediaTotalSounds, 0),
    NAT("GLMediaPlayer_nativeGetTotalMusics", MediaTotalMusics, 0),
    NAT("GLMediaPlayer_nativeSetStopOnSound", MediaSetStopOnSound, 0),
    NAT("GLMediaPlayer_nativeSetStopOnMusic", MediaSetStopOnMusic, 0),
#undef NAT
};

static int bind_natives(void) {
  int missing = 0;
  for (unsigned i = 0; i < sizeof k_natives / sizeof k_natives[0]; i++) {
    uintptr_t a = so_try_find_addr_rx(&g_mod, k_natives[i].sym);
    memcpy((uint8_t *)&g_n + k_natives[i].off, &a, sizeof a); /* a function pointer's slot */
    if (!a) {
      debugPrintf("[boot] %s native %s%s\n", k_natives[i].required ? "MISSING" : "no", k_natives[i].sym,
                  k_natives[i].required ? "" : " (optional)");
      missing += k_natives[i].required;
    }
  }
  return missing;
}

uintptr_t hx_engine_sym(const char *name) { return so_try_find_addr_rx(&g_mod, name); }

int hx_load_engine(void) {
  char path[512];
  snprintf(path, sizeof path, "%s/%s", dcr_game_root(), HX_LIB);
  int rc = so_load(&g_mod, path, NULL, PORT_SO_REGION_BYTES);
  if (rc < 0) {
    const char *why = rc == -1 ? "cannot open it, or it is not a 32-bit ARM ELF"
                    : rc == -2 ? "out of memory"
                    : rc == -3 ? "larger than PORT_SO_REGION_BYTES"
                    : rc == -4 ? "too many program headers" : "?";
    debugPrintf("[boot] so_load(%s) failed rc=%d: %s\n", path, rc, why);
    return -1;
  }
  so_relocate(&g_mod);
  const int missing = so_resolve(&g_mod, dcr_imports, dcr_imports_count, 1);
  debugPrintf("[boot] %s %u KB  staged %p -> %p  (%d unresolved imports)\n", g_mod.base_name,
              (unsigned)(g_mod.load_size >> 10), g_mod.load_base, g_mod.load_virtbase, missing);
  so_fix_kuser_helpers(&g_mod);
  so_finalize(&g_mod);
  so_flush_caches(&g_mod);
  if (bind_natives()) {
    debugPrintf("[boot] %s is not the H.A.W.X library this port knows\n", HX_LIB);
    return -2;
  }
  debugPrintf("[boot] engine: H.A.W.X, mapped at %p\n", g_mod.load_virtbase);
  return 0;
}

/* Android runs a library's constructors inside System.loadLibrary. */
void hx_run_constructors(void) {
  so_execute_init_array(&g_mod);
  debugPrintf("[boot] %s constructors done\n", HX_LIB);
}
