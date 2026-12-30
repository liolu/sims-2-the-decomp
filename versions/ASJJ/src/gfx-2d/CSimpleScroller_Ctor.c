/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} S16;
typedef struct {
    s32 a, b;
} P2;
typedef enum {
    Z0 = 0
} ZE;

void *IVBlankProcess_Ctor(void *, s32, s32);
extern u8 CSimpleScroller_vtable[];
extern P2 data_021314c4;
extern s32 gScreen;

/* Constructor of the scroller of a large map on isAffine bgLayer: control = BGxCNT, isAffine = affine isAffine
 * flag, tileOffset = tile offset. */
void *CSimpleScroller_Ctor(CSimpleScroller *self, S16 control, s32 bgLayer, s32 isAffine, u8 arg4, s32 tileOffset,
                           s32 fillValue) {
    volatile s32 t[3];
    ZE z;
    s32 w;
    s32 v0;
    s32 v1;
    s32 z2;

    IVBlankProcess_Ctor(self, 1, 0);
    self->vtable     = CSimpleScroller_vtable;
    self->control    = control.v;
    self->bgLayer    = bgLayer;
    self->isAffine   = isAffine;
    self->unk_25     = arg4;
    self->tileOffset = tileOffset;
    self->fillValue  = fillValue;
    z                = Z0;
    self->prevX      = z;
    self->prevY      = z;
    self->posX       = z;
    self->posY       = z;
    self->unk_70     = z;
    self->unk_74     = z;
    self->fromX      = z;
    self->fromY      = z;
    self->targetX    = z;
    self->targetY    = z;
    self->needRedraw = 1;
    if (isAffine != 0) {
        v0 = 0x20;
    } else {
        v0 = 0x40;
    }
    self->enabled  = z;
    self->rowBytes = v0;
    if (isAffine != 0) {
        v1 = 1;
    } else {
        v1 = 2;
    }
    self->entryBytes             = v1;
    *(P2 *) ((u8 *) self + 0x40) = data_021314c4;
    z2                           = 0;
    t[0]                         = z2;
    t[1]                         = z2;
    self->prevX                  = z2;
    w                            = t[1];
    t[2]                         = w;
    self->prevY                  = w;
    self->oldCol                 = z2;
    self->oldRow                 = z2;
    self->stepCount              = z2;
    self->screenMap              = (gScreen << 21) + 0x6000000 + (((u32) (control.v << 19) >> 27) << 11);
    if (isAffine != 0) {
        self->affineRegs = 0x4000028 + ((bgLayer - 2) << 3) + (gScreen << 12);
        self->tileOffset = self->tileOffset | (self->tileOffset << 8);
    } else {
        self->scrollRegs = 0x4000010 + (bgLayer << 2) + (gScreen << 12);
    }
    return self;
}
