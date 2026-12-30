/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 CCreateASimMenu_vtable;
extern u8 CCreateASim_Tan_vtable;
extern u8 data_ov003_0214f704;

void SpriteGroup_Ctor(u8 *arg0, s32 arg1);
s32 CActorHero_GetSkinTone(s32 arg0);
void SpriteGroup_AddFromTable(u8 *arg0, u8 *arg1, s32 arg2);

/* Constructor of the tan page: remembers the current tone at +0x10, loads five sprites and sets the closing delay
 * to 30 frames. */
u8 *CCreateASim_Tan_Ctor(CCreateASim_Tan *self, u8 *menu) {
    CCreateASim *owner;
    u8 *sprite;

    self->vtable                 = &CCreateASimMenu_vtable;
    *(u8 **) (((u8 *) self) + 4) = menu;
    SpriteGroup_Ctor((u8 *) &self->sprites, 32);
    self->vtable = &CCreateASim_Tan_vtable;
    self->unk_11 = 0;
    self->choice = 0;
    self->unk_13 = 30;
    self->unk_14 = 0;
    owner        = self->menu;
    self->unk_10 = (u8) CActorHero_GetSkinTone(*(s32 *) ((u8 *) owner + owner->gender * 4 + 72));
    SpriteGroup_AddFromTable((u8 *) &self->sprites, &data_ov003_0214f704, 5);
    sprite = *(u8 **) (self->sprites + 8);
    *(u32 *) (sprite + 4) &= ~1;
    sprite = *(u8 **) (self->sprites + 12);
    *(u32 *) (sprite + 4) &= ~1;
    return ((u8 *) self);
}
