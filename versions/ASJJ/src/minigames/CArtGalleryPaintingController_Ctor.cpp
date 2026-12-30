/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

struct Grid {
    u8 cell[32][48];
    s32 f600;
    u8 f604;
    u8 f605;
};

struct Ent {
    u8 pad[0x300];
    u8 f300;
    u8 f301;
};

extern "C" {
extern u8 CArtGalleryPaintingController_vtable[];
extern Ent gPaintings[];
void CController_Ctor(...);
void ControllerParams_Ctor(u8 *arg0);
void ControllerParams_SetType(u8 *arg0, s32 arg1);
u8 *Mem_NewArray(s32, s32, s32);
Grid *Mem_New(s32, s32, s32);
void Painting_Unpack(Grid *, Ent *);
u8 *RomBin_Get(s32);
void ModelRes_LoadPaletteData(void *, s32, u8 *, s32, s32, s32);
void CArtGalleryPaintingController_UploadTexture(u8 *);
void ModelRes_LoadTextureData(void *, s32, u8 *, s32, u8);

/* Constructor of a paintable picture controller (type 0xF): allocates the 48 x 32 grid (+0x30) and reloads the
 * saved paint if the picture was already painted. */
u8 *CArtGalleryPaintingController_Ctor(u8 *self, u8 *arg1) {
    u8 *paramBlock;
    Grid *canvas;
    Ent *painting;
    u32 i;
    u32 j;
    u8 *texel;
    u8 *palette;

    CController_Ctor(self, arg1, self + 0x18);
    *(u32 *) self = (u32) CArtGalleryPaintingController_vtable;
    paramBlock    = self + 0x18;
    ControllerParams_Ctor(paramBlock);
    ControllerParams_SetType(paramBlock, 0xF);
    *(u32 *) (paramBlock + 0x10) = 0;
    *(u32 *) (self + 0x3C)       = 0;
    *(u32 *) (self + 0x40)       = 0;
    *(u32 *) (self + 0x44)       = 0;
    *(u32 *) (self + 0x4C)       = 0;
    *(u16 *) (self + 0x10)       = 0xF;
    ((VA *) self)->f3(*(s32 *) (arg1 + 4));
    *(u8 **) (self + 0x34) = Mem_NewArray(0x400, 3, 4);
    canvas                 = Mem_New(0x608, 3, 4);
    if (canvas != 0) {
        canvas->f605 = 0;
        for (i = 0; i < 32; i++) {
            for (j = 0; j < 48; j++) {
                canvas->cell[i][j] = 1;
            }
        }
        canvas->f600 = 4;
    }
    *(Grid **) (self + 0x30) = canvas;
    *(u8 *) (self + 0x2C)    = 0;
    *(u8 *) (self + 0x2D)    = 0;
    painting                 = &gPaintings[*(s32 *) (self + 0x28)];
    if (painting->f300 & 1) {
        *(s32 *) (self + 0x48) = painting->f301;
        *(u8 *) (self + 0x2D)  = 1;
        Painting_Unpack(*(Grid **) (self + 0x30), painting);
        (*(Grid **) (self + 0x30))->f605 = painting->f301;
        palette                          = RomBin_Get(0x178C) + (*(Grid **) (self + 0x30))->f605 * 32;
        ModelRes_LoadPaletteData(*(u8 **) (self + 4) + 0x1A4, 0, palette, 0x20, 0, 0);
        CArtGalleryPaintingController_UploadTexture(self);
    } else {
        *(s32 *) (self + 0x48) = 0;
        palette                = RomBin_Get(0x178C) + (*(Grid **) (self + 0x30))->f605 * 32;
        ModelRes_LoadPaletteData(*(u8 **) (self + 4) + 0x1A4, 0, palette, 0x20, 0, 0);
        for (texel = *(u8 **) (self + 0x34); texel < *(u8 **) (self + 0x34) + 0x400; texel++) {
            *texel = 0x11;
        }
        ModelRes_LoadTextureData(*(u8 **) (self + 4) + 0x1A4, 0, *(u8 **) (self + 0x34), 0x400, 0);
    }
    return self;
}
}
