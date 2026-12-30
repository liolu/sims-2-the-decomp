/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 a;
    u16 b;
} H2;

typedef struct {
    u8 c[4];
} B4;

typedef struct {
    u16 v;
} U16S;

void Bg_SetControl(s32 a, U16S b);
void Bg_LoadFile(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, H2 g, B4 h, s32 i);
void Screen_SetBlendAlpha(u8 a, u16 b);
extern u16 data_ov017_0214c36c;

/* Dirties the screen: shows the dust veil (file 0x2132) and the +0x14C icon, or thickens the veil by 4 levels if
 * it is already there. */
void CVacuumMGMenu_AddDust(CVacuumMGMenu *self) {
    H2 offset;
    B4 flags;
    u8 *bytePtr;
    u16 *halfPtr;

    if (self->hasDustVeil == 0) {
        Bg_SetControl(0, *(U16S *) &data_ov017_0214c36c);
        bytePtr    = (u8 *) &flags;
        bytePtr[0] = 0;
        bytePtr[1] = 0;
        bytePtr[2] = 0;
        bytePtr[3] = 0;
        halfPtr    = (u16 *) &offset;
        halfPtr[0] = 0;
        halfPtr[1] = 0;
        Bg_LoadFile(0, 0x2132, 1, 0x10, 0x10, 0, offset, flags, 1);
        self->hasDustVeil   = 1;
        self->blowDetected  = 0;
        self->blowAnimFrame = 0;
        self->blowBgBuffer  = 1;
        *(u32 *) (self->dustIconSprite + 4) |= 1;
        self->veilAlpha = 4;
        Screen_SetBlendAlpha(self->veilAlpha, (u16) (0x10 - self->veilAlpha));
        return;
    }
    self->veilAlpha += 4;
    if (self->veilAlpha >= 0x10) {
        self->veilAlpha = 0xf;
    }
    Screen_SetBlendAlpha(self->veilAlpha, (u16) (0x10 - self->veilAlpha));
}
