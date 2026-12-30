/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gBgLayers;
extern u8 gScreen;

typedef struct {
    s32 v;
} Fx;

/* Sets the vertical wave of layer layer: a1 = start angle, speed = speed, a3 = amplitude. */
void Bg_SetWaveY(s32 layer, Fx a1, Fx speed, Fx a3) {
    s32 v;
    u8 *t;
    u8 *o;
    v                  = *(s32 *) &gScreen;
    t                  = (u8 *) &gBgLayers + v * 472;
    o                  = t + 8 + layer * 116;
    *(s32 *) (o + 96)  = a1.v;
    *(s32 *) (o + 104) = speed.v;
    *(s32 *) (o + 112) = a3.v;
    *(s32 *) (o + 20) |= 64;
}
