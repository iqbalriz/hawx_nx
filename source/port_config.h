/* port_config.h -- Tom Clancy's H.A.W.X's settings for the android32 runtime.
 *
 * Macros only: the runtime's C files, its assembly and the launcher all read
 * this (runtime/source/rt_settings.h). What each setting does is next to its
 * default in the runtime; runtime/docs/ lists them all. MIT.
 */
#ifndef PORT_CONFIG_H
#define PORT_CONFIG_H

/* ------------------------------------------------------------------ the game */
#define PORT_TITLE    "Tom Clancy's H.A.W.X"
#define PORT_NAME     "hawx_nx"
#define PORT_PACKAGE  "com.gameloft.android.GAND.GloftHAWX.Hawx"
#define PORT_BANNER   "hawx_nx: Tom Clancy's H.A.W.X (Gameloft, armeabi)"

/* the APK has no armeabi-v7a folder: the game is built for armeabi (ARMv5TE) */
#define PORT_ABI_DIR "lib/armeabi/"

/* libhawx.so is 7 MB on disk; each module is mapped into its own region
 * (a larger one is refused by so_load, -3), its bss included */
#define PORT_SO_REGION_BYTES (32u * 1024 * 1024)

/* The APK, by what is in it: the game's library. Nothing else is loaded: the
 * Java does not run. */
#define PORT_APK_DESC "Tom Clancy's H.A.W.X (lib/armeabi/libhawx.so)"
#define PORT_APK_ROLES                                                                       \
  {.what = "the game",                                                                       \
   .need = (const char *const[]){"lib/armeabi/libhawx.so", NULL},                       \
   .flags = RT_APK_HIGHEST_VERSION}

/* The game reads /sdcard/gameloft/games/hawx/ (the installer's folder is
 * "Hawx"; the SD card ignores case): the player's own "gameloft" folder, in
 * the game folder on the SD card. */
#define RT_PATH_SD_SUBDIRS "gameloft"
#define RT_PATH_EXTRA_DIRS "gameloft", "gameloft/games", "gameloft/games/Hawx"

/* ------------------------------------------------------------------ launcher */
#define PORT_LAUNCHER_START_NOTE "(the first start unpacks the game's library from the APK)"
#define PORT_LAUNCHER_BYLINE     "by Iqbalriz (the Switch port); the game by Gameloft"

/* ------------------------------------------------------------------ frames, input */
#define RT_BOOST_WATCH_THREAD 1  /* boost the long (loading) frames */
#define RT_GL_BLIT            1  /* the movies (hx_video.c) */
#define RT_PAD_MAX_PLAYERS    8  /* every controller plays (hx_game.c merges them) */

#endif
