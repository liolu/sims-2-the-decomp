/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Ch {
    u8 pad[0x14];
    s32 x14;
    s32 x18;
    s32 x1c;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2c;
    u8 pad30[8];
    u16 x38;
    u8 pad3a[0x74 - 0x3a];
} Ch;
extern s32 gScreen;
extern u8 gBgLayers;

/* Zeroes position, speed, target and flags of layer layer, as well as its scroll registers. */
void Bg_ResetLayer(s32 layer) {
    volatile s32 t[6];
    Ch *state = (Ch *) ((u8 *) &gBgLayers + gScreen * 0x1D8 + 8) + layer;
    s32 v;
    t[0]                                               = 0;
    t[1]                                               = 0;
    state->x14                                         = 0;
    state->x38                                         = 0;
    state->x28                                         = t[0];
    v                                                  = t[1];
    t[5]                                               = v;
    t[2]                                               = v;
    state->x2c                                         = v;
    state->x20                                         = t[0];
    v                                                  = t[5];
    t[3]                                               = v;
    state->x24                                         = v;
    state->x18                                         = t[0];
    v                                                  = t[5];
    t[4]                                               = v;
    state->x1c                                         = v;
    ((u16 *) (0x4000010 + (gScreen << 12)))[layer * 2] = 0;
    ((u16 *) (0x4000012 + (gScreen << 12)))[layer * 2] = 0;
}
