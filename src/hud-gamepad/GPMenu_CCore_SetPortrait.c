/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
#include "nds_regs.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} H4;
typedef struct {
    u8 a, b, c, d;
} B4;
typedef struct {
    s32 v18;
    s32 v1c;
    s32 v20;
    s32 v24;
    H4 h28;
    B4 b2c;
    H4 h30;
    B4 b34;
} Fr;
extern s32 gScreen;
void Bg_SetControl(s32 a, U16One b);
void Bg_SetScroll(s32 a, s32 b, s32 c);
void Screen_SetDisplayBits(s32 a);
void Bg_ClearLayerWithTile(s32 a, s32 b);
void Bg_ClearLayerByControl(u16 *p);
void Bg_LoadFileWithControl(U16One a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, H4 h, B4 i, s32 j);
void Bg_LoadFile(s32 a, s32 b, s32 c, s32 d, s32 e, s32 e2, H4 f, B4 g, s32 h);
void Bg_CopyFilePalette(s32 a, s32 b, s32 c, s32 d);

/* Requests display of image image with palette palette (rom.bin files); 0xFFFF shows the default rotating image. */
void GPMenu_CCore_SetPortrait(GPMenu_CCore *self, u16 image, u16 palette) {
    Fr locals;
    u16 *layerControl;
    s32 tileBase;
    s32 windowX;
    s32 windowY;
    u8 *rectBytes;
    u16 *posWords;

    self->portraitImage   = image;
    self->portraitPalette = palette;
    switch (self->portraitState) {
        case 0:
            Bg_SetControl(3, *(U16One *) ((u8 *) self + 0xC0 + (self->portraitBuffer) * 2));
            Bg_SetScroll(3, (-self->portraitScrollX) << 16, (-self->portraitScrollY) << 16);
            Screen_SetDisplayBits(0x2000);
            *(volatile u16 *) REG_WININ_SUB  = 0x3f;
            *(volatile u16 *) REG_WINOUT_SUB = 0x37;
            windowX                          = self->portraitWindowX;
            *(volatile u16 *) REG_WIN0H_SUB  = (u16) ((windowX + 0x48) | (windowX << 8));
            windowY                          = self->portraitWindowY;
            *(volatile u16 *) REG_WIN0V_SUB  = (u16) ((windowY + 0x58) | (windowY << 8));
            self->portraitState              = 2;
            Bg_ClearLayerWithTile(3, 1);
            self->isRotatingImage = 0;
            if (self->portraitImage == 0xffff) {
                locals.v18            = 0;
                locals.v20            = 0;
                self->spinAngle       = 0;
                locals.v1c            = 0x80;
                locals.v24            = 0x80;
                self->spinSpeed       = 0x80;
                tileBase              = 1;
                self->isRotatingImage = 1;
                self->spinDrag        = 0;
                if (self->portraitBuffer == 0) {
                    layerControl = (u16 *) ((u8 *) self + 0xC2);
                    tileBase     = 0x79;
                } else {
                    layerControl = (u16 *) ((u8 *) self + 0xC0);
                }
                Bg_ClearLayerByControl(layerControl);
                rectBytes    = (u8 *) &locals.b2c;
                rectBytes[0] = 0;
                rectBytes[1] = 0;
                rectBytes[2] = 0;
                rectBytes[3] = 0;
                posWords     = (u16 *) &locals.h28;
                posWords[0]  = 0;
                posWords[1]  = 0;
                Bg_LoadFileWithControl(*(U16One *) layerControl, 0x1a5a, tileBase, 0, 0, 0, 0, locals.h28, locals.b2c, 5);
                self->portraitImage   = 0x1a5a;
                self->portraitPalette = 0x1a5a;
            }
            Bg_ClearLayerWithTile(3, 0);
            rectBytes    = (u8 *) &locals.b34;
            rectBytes[0] = 0;
            rectBytes[1] = 0;
            rectBytes[2] = 0;
            rectBytes[3] = 0;
            posWords     = (u16 *) &locals.h30;
            posWords[0]  = 0;
            posWords[1]  = 0;
            Bg_LoadFile(3, self->portraitImage, 1, 0x50, 0x50, 0xb0, locals.h30, locals.b34, 0);
            Bg_CopyFilePalette((s32) ((u8 *) 0x5000000 + (*(s32 *) &gScreen << 10)) + 0xa0, self->portraitPalette, 0x50, 0xb0);
            return;
        case 2:
            self->portraitState  = 3;
            self->portraitFrame  = 0;
            self->portraitFrames = 4;
            return;
        case 1:
            self->portraitState  = 3;
            self->portraitFrame  = 0;
            self->portraitFrames = 1;
        case 3:
        default:
            return;
    }
}
