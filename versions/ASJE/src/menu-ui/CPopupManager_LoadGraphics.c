/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} U16One_02058b3c;

extern u8 data_0211e780;

void Screen_PushCurrent(s32 a);
void Screen_PopCurrent(void);
u16 Bg_GetControl(void *p);
void Bg_SetControlHidden(void *p, U16One_02058b3c v);
void BgControl_Assign(u8 *p, void *q, u16 v);
void Bg_FillTile(void *p, u16 a, s32 b);
void Bg_CopyTiles(void *p, u16 a, s32 b, s32 c);
s32 RomBin_GetUnpacked(s32 a);

/* Prepares the message layer from +0xD90 (layer), +0xD94, +0xD98 and +0xD9C (first tile), and copies the tiles of
 * files 0x21E7, 0x21EB, 0x21E9, 0x21E5 and 0x21E3 into it. */
void CPopupManager_LoadGraphics(CPopupManager *self) {
    u16 savedControl[2];

    Screen_PushCurrent(1);
    savedControl[0] = Bg_GetControl((void *) self->unk_D90);
    savedControl[1] = savedControl[0];
    BgControl_Assign((u8 *) &self->unk_6, &data_0211e780, savedControl[0]);
    self->unk_6 = (u16) ((self->unk_6 & ~0x1c) | (((u16) * (s32 *) &self->unk_D94 & 7) << 2));
    self->unk_6 = (u16) ((self->unk_6 & ~0x1f00) | (((u16) * (s32 *) &self->unk_D98 & 0x1f) << 8));
    self->unk_6 = self->unk_6 & ~3;
    Bg_SetControlHidden((void *) self->unk_D90, *(U16One_02058b3c *) &self->unk_6);
    Bg_FillTile((void *) self->unk_D90, (u16) * (s32 *) &self->unk_D9C, 0);
    Bg_CopyTiles((void *) self->unk_D90, (u16) (self->unk_D9C + 1), 0x12, RomBin_GetUnpacked(0x21e7));
    Bg_CopyTiles((void *) self->unk_D90, (u16) (self->unk_D9C + 0x13), 9, RomBin_GetUnpacked(0x21eb));
    Bg_CopyTiles((void *) self->unk_D90, (u16) (self->unk_D9C + 0x1c), 9, RomBin_GetUnpacked(0x21e9));
    Bg_CopyTiles((void *) self->unk_D90, (u16) (self->unk_D9C + 0x25), 9, RomBin_GetUnpacked(0x21e5));
    Bg_CopyTiles((void *) self->unk_D90, (u16) (self->unk_D9C + 0x2e), 9, RomBin_GetUnpacked(0x21e3));
    Bg_SetControlHidden((void *) self->unk_D90, *(U16One_02058b3c *) &savedControl[1]);
    Screen_PopCurrent();
}
