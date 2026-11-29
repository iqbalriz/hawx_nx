/* hx.h -- the Tom Clancy's H.A.W.X side of the port: the pieces that
 * stand in for the game's Java (the activity, its GLSurfaceView renderer, the
 * sound player, the resource loader), talking to each other. MIT. */
#ifndef HX_H
#define HX_H
#include <stddef.h>
#include <stdint.h>

#include "jni.h"

/* ------------------------------------------------------------ the library */
/* The natives libhawx.so exports: (env, class, args...), all static methods.
 * NULL when the library lacks one. Signatures from the APK's classes.dex;
 * argument meanings from the Java that calls them. hx_loader.c fills this in. */
typedef struct {
  /* GameRenderer */
  /* nativeInit(type of phone, view width, view height, language) */
  void (*RendererInit)(void *env, void *cls, jint phone, jint w, jint h, jint lang);
  void (*RendererResize)(void *env, void *cls, jint w, jint h);
  void (*RendererRender)(void *env, void *cls);
  void (*RendererDone)(void *env, void *cls);
  /* GameGLSurfaceView: nativeOnTouch(action 1 down / 0 up / 2 move, x, y,
   * pointer id), x and y in the view's pixels */
  void (*Touch)(void *env, void *cls, jint action, jint x, jint y, jint id);
  void (*ViewPause)(void *env, void *cls);
  void (*ViewResume)(void *env, void *cls);
  /* Hawx (the activity) */
  void (*GameInit)(void *env, void *cls, jint zero);
  void (*KeyDown)(void *env, void *cls, jint code);
  void (*KeyUp)(void *env, void *cls, jint code);
  jint (*CanInterrupt)(void *env, void *cls);
  void (*Accelerator)(void *env, void *cls, float x, float y, float z);
  void (*Orientation)(void *env, void *cls, float x, float y, float z);
  /* GLMediaPlayer */
  void (*MediaInit)(void *env, void *cls, jint zero);
  jint (*MediaTotalSounds)(void *env, void *cls);
  jint (*MediaTotalMusics)(void *env, void *cls);
  void (*MediaSetStopOnSound)(void *env, void *cls, jint on);
  void (*MediaSetStopOnMusic)(void *env, void *cls, jint on);
} HxNatives;

extern HxNatives g_n;

int hx_load_engine(void);        /* load, relocate, resolve, map the module; 0 on success */
void hx_run_constructors(void);
/* an export of libhawx.so, or 0 */
uintptr_t hx_engine_sym(const char *name);

/* ---------------------------------------------------------- the Java side */
void hx_java_init(void);
int hx_quit_requested(void);
int hx_language(void); /* the game's number for [game] language */
void hx_java_movie_shown(void); /* a movie just ended: its repeated requests are ignored */
int hx_java_take_skipped_movie(void); /* 1 once after a movie asked for and not played */

/* ------------------------------------------------------------- the game */
int hx_game_run(void);

/* ------------------------------------------------------------- sound */
/* hx_audio.c: GLMediaPlayer, through audout. The Java has one MediaPlayer per
 * sound id and one per music id (two separate id ranges), each made from the
 * file the library names (loadSound / loadMusic(id, path)); play(id, loop)
 * restarts it, setSoundVolume(id, v) sets one sound's volume,
 * setMusicVolume(v) every music's. The files are .ogg. */
enum { HX_SND = 0, HX_MUS = 1 };
int hx_audio_init(void);
void hx_audio_shutdown(void);
void hx_audio_pause(int paused);          /* HOME: everything holds */
void hx_audio_register(int kind, int id, const char *path);
void hx_audio_unregister(int kind, int id);
int hx_audio_loaded(int kind, int id);
void hx_audio_play(int kind, int id, int loop);
void hx_audio_stop(int kind, int id);
void hx_audio_pause_id(int kind, int id, int paused);
int hx_audio_playing(int kind, int id);   /* started, not over, not paused */
int hx_audio_paused(int kind, int id);
void hx_audio_stop_all(int kind);
void hx_audio_set_volume(int kind, int id, float volume); /* id < 0: every one */
int hx_audio_duration_ms(int kind, int id);

/* ------------------------------------------------------------- the movies */
/* hx_video.c: the intro (MP4), played by FFmpeg
 * between the engine's frames */
void hx_video_request(const char *name);
int hx_video_pending(void);
int hx_video_begin(void);  /* 1: playing */
int hx_video_active(void);
void hx_video_skip(void);
void hx_video_draw(void);  /* one frame's picture, before the swap */
void hx_video_end(void);
void hx_video_mix(int16_t *out, int frames, int out_rate, float gain); /* from the mixer */

/* ------------------------------------------------------------- the data */
/* hx_res.c: a file of the APK (res/raw/...) or of the game's .pak archives,
 * whole, in a malloc'ed buffer; NULL if there is none */
uint8_t *hx_apk_read(const char *entry, size_t *len);
/* a movie the game names (".../data/video/x.mp4") as a file on the SD card:
 * itself if it is there, else taken out of the .pak that holds it into
 * <game folder>/cache/; 0 when found */
int hx_movie_file(const char *name, char *out, size_t cap);

/* ------------------------------------------------------------- GL */
void hx_gltrace_report(void);           /* hx_gltrace.c */
uintptr_t hx_gltrace_wrap(const char *name, uintptr_t real);
void hx_gl_set_window(int w, int h);    /* hx_gl.c */
void hx_gl_report(void);

/* hx_saltynx.c: the frame rate for SaltyNX's overlays (Status Monitor) */
void hx_saltynx_init(int width, int height);
void hx_saltynx_second(unsigned fps); /* once a second: the frames of the last second */

#endif /* HX_H */
