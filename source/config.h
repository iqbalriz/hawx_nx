/* config.h -- Tom Clancy's H.A.W.X's own constants (the runtime's settings
 * are in port_config.h).
 *
 * com.gameloft.android.GAND.GloftHAWX.Hawx 3.5.0, armeabi: libhawx.so is the
 * whole game (Irrlicht + gameswf, OpenGL ES 1, ARMv5TE, soft-float; its only
 * thread is the network's). Its Java is a GLSurfaceView activity; what the
 * library asks of it is small -- the sound (GLMediaPlayer: one MediaPlayer per
 * sound and per music), the data folder, the movies and a few activity
 * methods -- and is done here. MIT.
 */
#ifndef HX_CONFIG_H
#define HX_CONFIG_H

#include "rt_settings.h"

#define HX_LIB "libhawx.so"
#define HX_PACKAGE PORT_PACKAGE

/* The Java classes whose natives the library exports */
#define HX_PKG "com/gameloft/android/GAND/GloftHAWX/Hawx/"
#define HX_CLS_GAME     HX_PKG "Hawx"
#define HX_CLS_RENDERER HX_PKG "GameRenderer"
#define HX_CLS_VIEW     HX_PKG "GameGLSurfaceView"
#define HX_CLS_MEDIA    HX_PKG "GLMediaPlayer"

/* The game takes the view's size (GameRenderer.nativeInit(phone, w, h, lang))
 * and touches in the same pixels (the Java passes MotionEvent's x and y
 * unscaled). The size is [graphics] render_size; these are the largest it can
 * be. */
#define HX_MAX_W 1280
#define HX_MAX_H 720

/* Where the player's files are, as the game names them (GameRenderer.
 * GetAppPath(): external storage + "/gameloft/games/hawx/"; dcr_path.c maps it) */
#define HX_DATA_DIR "/sdcard/gameloft/games/hawx"

#endif /* HX_CONFIG_H */
