/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gBgLayers;
extern volatile s32 gScreen;

/* Scrolls layer layer to targetX (targetX, targetY) in 16.16 over frames frames. */
void Bg_ScrollTo(s32 layer, s32 targetX, s32 targetY, s16 frames) {
    volatile s32 tmp[4];
    u8 *state;
    state                   = (u8 *) &gBgLayers + gScreen * 0x1D8 + 8 + layer * 0x74;
    tmp[0]                  = targetX;
    tmp[2]                  = targetX;
    *(s32 *) (state + 0x30) = targetX;
    tmp[1]                  = targetY;
    tmp[3]                  = targetY;
    *(s32 *) (state + 0x34) = targetY;
    *(s16 *) (state + 0x38) = frames;
    *(s32 *) (state + 0x14) = *(s32 *) (state + 0x14) | 1;
}
