/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s16 Oam_AllocTiles(M2C_UNK, u16, u32);

typedef struct Func02016878Obj {
    u8 unk_00[0x10];
    s32 unk_10;
    u8 unk_14[0x30];
    u16 unk_44;
    s16 unk_46;
} Func02016878Obj;

/* Reserves the video tiles of the sprite and stores their position at +0x46 (0xFFFF = none). */
void CActorSprite_AllocTiles(Func02016878Obj *self, M2C_UNK tileData) {
    self->unk_46 = Oam_AllocTiles(tileData, self->unk_44, (u32) (self->unk_10 << 0x12) >> 0x1F);
}
