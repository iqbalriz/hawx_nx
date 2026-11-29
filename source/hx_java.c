/* hx_java.c -- the Java side of Tom Clancy's H.A.W.X, as the library sees it.
 *
 * Gameloft's Java (Hawx, GameRenderer, GLMediaPlayer, the installer and its
 * licence screens, GLive, the IGP activity) does not run here: hx_game.c does
 * what the activity and the renderer did. What the LIBRARY calls back through
 * JNI is small, all of it static methods:
 *
 *   Hawx           quitting, trophies, the browser and GLive, Wi-Fi, sending
 *                  the app away
 *   GameRenderer   GetAppPath(): the data folder
 *   GLMediaPlayer  the sound (one MediaPlayer per sound and per music) and
 *                  the movie player
 *
 * The answers are those of the full game on a phone with no network. Anything
 * else the library asks for is logged once as unhandled (jni_core.c): that
 * list is the to-do list. MIT.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <switch.h>

#include "hx.h"
#include "config.h"
#include "dcr_config.h"
#include "jni.h"
#include "rt_applet.h"
#include "util.h"

#define H(fn) static jvalue fn(JObj *self, const jvalue *a, const JMethod *m)

static int g_quit;

int hx_quit_requested(void) { return g_quit; }

/* GameRenderer.GetPhoneLanguage(): the phone's ISO-3 language as the game
 * numbers it: eng 1, fra 2, ita 3, spa 4, deu 5, jpn 6 (anything else 1).
 * hx_language_codes[] is in that order. */
int hx_language(void) {
  const int i = dcr_config()->language;
  return i >= 0 && i < 6 ? i + 1 : 1;
}

/* Hawx.Exit(): System.exit -- the game's own quit */
H(h_exit) {
  debugPrintf("[java] Exit(): closing the game\n");
  g_quit = 1;
  return jv_none();
}

/* GameRenderer.GetAppPath(): getExternalStorageDirectory() +
 * "/gameloft/games/hawx/", as bytes (String.getBytes) */
H(h_app_path) {
  static const char k_path[] = HX_DATA_DIR "/";
  const jsize n = (jsize)(sizeof k_path - 1);
  JObj *arr = jni_array('B', n);
  if (arr)
    memcpy(arr->a.data, k_path, (size_t)n);
  return jv_l(arr);
}

/* ------------------------------------------------------------ GLMediaPlayer */
static const char *arg_str(const jvalue *a, int i) { return a[i].l ? jni_utf(a[i].l) : NULL; }

H(h_snd_load) { hx_audio_register(HX_SND, a[0].i, arg_str(a, 1)); return jv_none(); }
H(h_mus_load) { hx_audio_register(HX_MUS, a[0].i, arg_str(a, 1)); return jv_none(); }
H(h_snd_unload) { hx_audio_unregister(HX_SND, a[0].i); return jv_none(); }
H(h_mus_unload) { hx_audio_unregister(HX_MUS, a[0].i); return jv_none(); }
/* isSoundLoaded(id): 1 once its MediaPlayer exists */
H(h_snd_loaded) { return jv_i(hx_audio_loaded(HX_SND, a[0].i)); }
/* playSound(id, loop) / playMusic(id, loop): from the start; loop != 0 loops */
H(h_snd_play) { hx_audio_play(HX_SND, a[0].i, a[1].i); return jv_none(); }
H(h_mus_play) { hx_audio_play(HX_MUS, a[0].i, a[1].i); return jv_none(); }
H(h_snd_stop) { hx_audio_stop(HX_SND, a[0].i); return jv_none(); }
H(h_mus_stop) { hx_audio_stop(HX_MUS, a[0].i); return jv_none(); }
H(h_snd_pause) { hx_audio_pause_id(HX_SND, a[0].i, 1); return jv_none(); }
H(h_mus_pause) { hx_audio_pause_id(HX_MUS, a[0].i, 1); return jv_none(); }
H(h_snd_resume) { hx_audio_pause_id(HX_SND, a[0].i, 0); return jv_none(); }
H(h_mus_resume) { hx_audio_pause_id(HX_MUS, a[0].i, 0); return jv_none(); }
/* isMediaPlaying(id): the SOUND id's player plays; isMusicPlaying(id): the music's */
H(h_snd_playing) { return jv_i(hx_audio_playing(HX_SND, a[0].i)); }
H(h_mus_playing) { return jv_i(hx_audio_playing(HX_MUS, a[0].i)); }
H(h_snd_stop_all) { hx_audio_stop_all(HX_SND); return jv_none(); }
H(h_mus_stop_all) { hx_audio_stop_all(HX_MUS); return jv_none(); }
/* setSoundVolume(id, v): that sound's player; setMusicVolume(v): every music */
H(h_snd_volume) { hx_audio_set_volume(HX_SND, a[0].i, a[1].f); return jv_none(); }
H(h_mus_volume) { hx_audio_set_volume(HX_MUS, -1, a[0].f); return jv_none(); }
H(h_duration) { return jv_i(hx_audio_duration_ms(HX_SND, a[0].i)); }
/* getSoundStatus(id): the Java's player state -- 6 playing, 8 paused, 5
 * prepared (ready to play), 0 none */
H(h_snd_status) {
  const int id = a[0].i;
  if (!hx_audio_loaded(HX_SND, id))
    return jv_i(0);
  return jv_i(hx_audio_playing(HX_SND, id) ? 6 : hx_audio_paused(HX_SND, id) ? 8 : 5);
}
/* resetSound(id): the player back to its start (stopped) */
H(h_snd_reset) { hx_audio_stop(HX_SND, a[0].i); return jv_none(); }

/* GLMediaPlayer.loadMovie(name[, hide buttons]): MyVideoView plays
 * <name> (a full path) over the paused game on Android: the intro. Played by
 * the frame loop before the next frame (hx_video.c). A request for the movie
 * played last, while the requests keep coming (less than 5 s apart), is the
 * same request and is not played again. */
static char g_movie_last[256];
static u64 g_movie_tick;
static int g_movie_skipped;

/* the frame loop, after a movie was shown: its requests count from here */
void hx_java_movie_shown(void) { g_movie_tick = armGetSystemTick(); }

H(h_movie) {
  char *last = g_movie_last;
  const char *name = arg_str(a, 0);
  const u64 now = armGetSystemTick();
  const int again = name && !strcmp(name, last) && armTicksToNs(now - g_movie_tick) < 5000000000ull;
  g_movie_tick = now;
  if (again)
    return jv_none();
  snprintf(last, sizeof g_movie_last, "%s", name ? name : "");
  debugPrintf("[java] loadMovie(%s)%s\n", name ? name : "?", dcr_config()->intro_video ? "" : ": skipped");
  if (name && dcr_config()->intro_video)
    hx_video_request(name);
  else
    g_movie_skipped = 1;
  return jv_none();
}

/* A movie not played ([game] movies off) still pauses and resumes the game,
 * as MyVideoView's activity does on Android: the game waits on the title's
 * black screen for that resume. The frame loop asks once per movie. */
int hx_java_take_skipped_movie(void) {
  const int s = g_movie_skipped;
  g_movie_skipped = 0;
  return s;
}

#define GAME HX_CLS_GAME
#define REN HX_CLS_RENDERER
#define MP HX_CLS_MEDIA

const JMethodDef jni_method_defs[] = {
    {GAME, "Exit", "()V", h_exit},
    {GAME, "NotifyTrophy", NULL, jni_h_void},
    {GAME, "initialize_Trophy", NULL, jni_h_void},
    {GAME, "openBrowser", NULL, jni_h_void},
    {GAME, "OpenGLive", NULL, jni_h_void},
    {GAME, "launchGetGames", NULL, jni_h_void},
    {GAME, "SetIGPLanguage", NULL, jni_h_void},
    {GAME, "isWifiEnabled", NULL, jni_h_zero},
    {GAME, "enableWifi", NULL, jni_h_void},
    {GAME, "readFromFile", NULL, jni_h_void},
    {GAME, "Pause", NULL, jni_h_void},
    {GAME, "sendAppToBackground", NULL, jni_h_void}, /* the HOME button does that here */
    {REN, "GetAppPath", "()[B", h_app_path},
    {MP, "loadSound", NULL, h_snd_load},
    {MP, "loadMusic", NULL, h_mus_load},
    {MP, "unloadSound", NULL, h_snd_unload},
    {MP, "unloadMusic", NULL, h_mus_unload},
    {MP, "isSoundLoaded", NULL, h_snd_loaded},
    {MP, "playSound", NULL, h_snd_play},
    {MP, "playMusic", NULL, h_mus_play},
    {MP, "stopSound", NULL, h_snd_stop},
    {MP, "stopMusic", NULL, h_mus_stop},
    {MP, "pauseSound", NULL, h_snd_pause},
    {MP, "pauseMusic", NULL, h_mus_pause},
    {MP, "resumeSound", NULL, h_snd_resume},
    {MP, "resumeMusic", NULL, h_mus_resume},
    {MP, "isMediaPlaying", NULL, h_snd_playing},
    {MP, "isMusicPlaying", NULL, h_mus_playing},
    {MP, "stopAllSounds", NULL, h_snd_stop_all},
    {MP, "stopAllMusic", NULL, h_mus_stop_all},
    {MP, "setSoundVolume", NULL, h_snd_volume},
    {MP, "setMusicVolume", NULL, h_mus_volume},
    {MP, "getSoundDuration", NULL, h_duration},
    {MP, "getSoundStatus", NULL, h_snd_status},
    {MP, "resetSound", NULL, h_snd_reset},
    {MP, "updateSound", NULL, jni_h_void},
    {MP, "loadMovie", NULL, h_movie},
    {MP, "ResumeMovie", NULL, jni_h_void},
    {NULL, NULL, NULL, NULL},
};

const JFieldDef jni_field_defs[] = {
    {NULL, NULL, NULL, 0, NULL},
};

const char *const jni_class_supers[][2] = {
    {NULL, NULL},
};

/* The game's own dex has no optional classes the library probes for. */
const char *const jni_missing_classes[] = {
    NULL,
};

void hx_java_init(void) {
  jni_init();
  debugPrintf("[java] JNI up\n");
}
