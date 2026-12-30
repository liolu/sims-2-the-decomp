/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 Music_OnPlayerEvent[];

const u32 gMusicCallbacks[1] = {(u32) &Music_OnPlayerEvent};
