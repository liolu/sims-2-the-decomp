/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK gBgLayers;
extern M2C_UNK data_02138f34;
extern s32 gScreen;

typedef struct {
    s32 v;
} Fx;

/* Sets the vertical scroll of layer layer to arg1 pixels on the current screen. */
void Bg_SetScrollYPixels(s32 layer, s32 arg1) {
    Fx a0;
    Fx a1;
    Fx b0;
    Fx b1;
    s32 v;
    s32 f;
    s32 o;
    u8 *p;

    v                   = arg1 << 16;
    o                   = layer * 0x74;
    f                   = gScreen * 0x1D8;
    p                   = (u8 *) &gBgLayers + f + o;
    a0.v                = v;
    b0                  = a0;
    *(s32 *) (p + 0x2C) = b0.v;
    a1.v                = v;
    b1                  = a1;
    *(s32 *) (p + 0x24) = b1.v;
    *(u32 *) ((u8 *) &data_02138f34 + f + o) |= 0x500;
}
