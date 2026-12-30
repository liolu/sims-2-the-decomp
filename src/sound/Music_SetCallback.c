#include "m2c.h"

extern s32 gMusicPool;

/* Installs the function called by the module player (callback); it receives an event code: 0 end, 1 loop, 4
 * marker, 5 order skip, 6 stop. */
void Music_SetCallback(s32 callback) {
    gMusicPool = callback;
}
