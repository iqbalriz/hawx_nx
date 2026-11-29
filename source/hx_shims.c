/* hx_shims.c -- the bionic symbols libhawx.so imports that the runtime has
 * no shim for, and the one it has that this port answers itself. MIT.
 *
 *   __dso_handle         the module's handle for __cxa_atexit (only its
 *                        address is used: the destructors registered with it
 *                        never run here)
 *   memccpy              copy up to and including the byte c (gameswf)
 *   __android_log_write  the game logs every native it enters ("Viiii...
 *                        Hawx_nativeAccelerator", "... nativePlayMusic"):
 *                        dozens of lines a frame. Those are dropped, and so
 *                        are empty lines; the rest goes to debug.log as the
 *                        runtime's own shim writes it.
 */
#include <stddef.h>
#include <string.h>

#include "imports.h"

void *b___dso_handle = &b___dso_handle;

void *b_memccpy(void *dst, const void *src, int c, size_t n) {
  unsigned char *d = dst;
  const unsigned char *s = src;
  for (size_t i = 0; i < n; i++) {
    d[i] = s[i];
    if (s[i] == (unsigned char)c)
      return d + i + 1;
  }
  return NULL;
}

int b___android_log_write(int prio, const char *tag, const char *text); /* bionic_core.c */

static int hx_log_write(int prio, const char *tag, const char *text) {
  if (!text)
    return 1;
  if (!strncmp(text, "Viiiiii", 7))
    return 1;
  const char *p = text;
  while (*p == '\n' || *p == '\r' || *p == ' ')
    p++;
  if (!*p)
    return 1;
  /* the game ends most lines with two newlines: one is enough */
  char buf[1024];
  size_t n = strlen(p);
  if (n >= sizeof buf)
    n = sizeof buf - 1;
  memcpy(buf, p, n);
  while (n && (buf[n - 1] == '\n' || buf[n - 1] == '\r' || buf[n - 1] == ' '))
    n--;
  buf[n] = 0;
  return b___android_log_write(prio, tag, buf);
}

const DynLibFunction port_imports[] = {{"__android_log_write", (uintptr_t)hx_log_write}};
const int port_imports_count = 1;
