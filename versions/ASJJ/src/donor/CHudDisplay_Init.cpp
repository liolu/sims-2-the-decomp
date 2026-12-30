/* compiler: 1.2/sp2p3  */
#include "classes.h"
/* func_02072310 from sims-2-the/src/auto/func_02072310.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
struct VA {
    virtual void f0();
    virtual void f1();
};
typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u8 a, b, c, d;
} B8;
extern "C" {
extern void Bg_SetControl(s32, S16);
extern void Bg_ClearLayerWithTile(s32, s32);
extern void Bg_FillTile(s32, s32, s32);
extern void Bg_LoadFileWithControl(S16, u16, u16, s32, s32, s32, s32, A16, B8, s32);
extern u16 data_0211f4f4[];

/* Prepares the HUD when entering a room: layer 2, image 0x101E, maximum meter length, then first draw. */
void CHudDisplay_Init(CHudDisplay *self) {
    S16 layerControl;
    volatile s32 l1c;
    volatile s32 l20;
    volatile s32 l24;
    volatile s32 l28;
    A16 destPos;
    B8 srcRect;
    volatile s32 l34;
    s32 maxPixels;
    u8 *rectBytes;
    u16 *posWords;
    s32 limit;

    self->length    = (u8) (self->length + 0);
    maxPixels       = ((self->length * 2 + 2) * 8 - 8) << 12;
    l1c             = maxPixels;
    l20             = maxPixels;
    self->maxPixels = maxPixels;
    limit           = self->maxPixels;
    l34             = limit;
    l24             = limit;
    if (self->targetPixels > limit) {
        l28                = limit;
        self->targetPixels = limit;
    }
    self->flags |= 1;

    layerControl.v = data_0211f4f4[0];
    Bg_SetControl(2, layerControl);
    Bg_ClearLayerWithTile(2, 0x30);
    Bg_FillTile(2, 0x30, 0);
    rectBytes    = (u8 *) &srcRect;
    rectBytes[0] = 0;
    rectBytes[1] = 0;
    rectBytes[2] = 0;
    rectBytes[3] = 0;
    posWords     = (u16 *) &destPos;
    posWords[0]  = 0;
    posWords[1]  = 0;
    Bg_LoadFileWithControl(layerControl, (u16) self->imageId, (u16) self->tileIndex, 0, 1, 1, 0x6f, destPos, srcRect, 2);
    self->flags |= 1;
    ((VA *) ((u8 *) self))->f0();
    self->notificationVisible = 0;
}
}
