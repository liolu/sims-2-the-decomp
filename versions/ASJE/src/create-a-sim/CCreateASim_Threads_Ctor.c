/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 CCreateASimMenu_vtable[];
extern u8 CCreateASim_Threads_vtable[];
extern u8 gState[];
extern u8 gWardrobe[];
extern u16 data_ov003_0215004c[];
extern u16 data_ov003_0215007c[];
extern u8 data_ov003_02150204[];
extern u8 data_ov003_0214fe18[];
extern u8 data_ov003_0214fdc4[];
extern u8 data_ov003_0214faa4[];

void SpriteGroup_Ctor(u8 *, s32);
s32 CActorHero_GetSpecialOutfit(s32);
void SpriteGroup_AddFromTable(u8 *, u8 *, s32);
void CCreateASim_Threads_UpdateCursor(u8 *, s32);
void CCreateASim_Threads_DrawIcons(u8 *);

/* Constructor of the clothes page: loads the sprites of the chosen gender and adds the outfits unlocked by bits
 * 0x20000 and 0x40000 of State. */
u8 *CCreateASim_Threads_Ctor(CCreateASim_Threads *self, u8 *menu) {
    u16 h14;
    u16 h16;
    u8 *categories;
    u8 *owner;
    s32 r;
    s32 t;

    self->vtable = CCreateASimMenu_vtable;
    self->menu   = menu;
    SpriteGroup_Ctor((u8 *) &self->sprites, 0x20);
    self->vtable                = CCreateASim_Threads_vtable;
    self->category              = 0;
    owner                       = self->menu;
    self->scrollPos             = (owner + *(u16 *) (owner + 0x76) * 12 + self->category * 2)[0x28];
    owner                       = self->menu;
    self->selectedItem          = (owner + *(u16 *) (owner + 0x76) * 12 + self->category * 2)[0x29];
    owner                       = self->menu;
    owner[0x40]                 = 0;
    self->unk_21                = 0;
    owner                       = self->menu;
    self->oldSpecialOutfit      = (u8) CActorHero_GetSpecialOutfit(*(s32 *) (owner + *(u16 *) (owner + 0x76) * 4 + 0x48));
    self->unk_1A                = 0;
    self->unk_1C                = 0;
    self->choice                = 0;
    self->closeTimer            = 0x1e;
    self->unk_22                = 0;
    self->oldClothingType       = (*(u8 **) gState)[0x12];
    categories                  = gWardrobe + *(u16 *) (menu + 0x76) * 0x30;
    self->categories            = categories;
    *(u16 *) (gWardrobe + 0x14) = 8;
    *(u16 *) (gWardrobe + 0x44) = 8;
    if ((*(s32 *) (*(u8 **) gState) & 0x20000) != 0) {
        ((volatile u16 *) data_ov003_0215004c)[2] += 2;
        ((volatile u16 *) data_ov003_0215007c)[2] += 2;
        if ((*(s32 *) (*(u8 *volatile *) gState) & 0x40000) == 0) {
            *(u8 *) (*(u8 **) (gWardrobe + 0x10) + 0x6c) = 0xa;
            *(u8 *) (*(u8 **) (gWardrobe + 0x40) + 0x6c) = 0xa;
        }
    }
    SpriteGroup_AddFromTable((u8 *) &self->sprites, data_ov003_02150204, 9);
    *(s32 *) (*(u8 **) (self->sprites + 0x18) + 0x10) |= 0x10000000;
    *(s32 *) (*(u8 **) (self->sprites + 0x18) + 4) &= ~1;
    if (*(u16 *) (self->menu + 0x76) == 0) {
        SpriteGroup_AddFromTable((u8 *) &self->sprites, data_ov003_0214fe18, 6);
    } else {
        SpriteGroup_AddFromTable((u8 *) &self->sprites, data_ov003_0214fdc4, 6);
    }
    owner = self->menu;
    if (*(u16 *) (owner + 0x74) == 7) {
        owner[0x40] = 0xfe;
        SpriteGroup_AddFromTable((u8 *) &self->sprites, data_ov003_0214faa4, 4);
        *(s32 *) (*(u8 **) (self->sprites + 0x44) + 4) &= ~1;
        *(s32 *) (*(u8 **) (self->sprites + 0x48) + 4) &= ~1;
    }
    CCreateASim_Threads_UpdateCursor(((u8 *) self), 1);
    *(s32 *) (*(u8 **) (self->sprites + 0x18) + 4) &= ~1;
    *(s32 *) (*(u8 **) (self->sprites + 0x1c) + 4) &= ~1;
    if (self->scrollPos != 0) {
        *(s32 *) (*(u8 **) (self->sprites + 0x18) + 4) |= 1;
    }
    if ((s32) * (u16 *) &self->scrollPos < (s32) ((u32) * (u16 *) (self->categories + self->category * 8 + 4) >> 1) - 3) {
        *(s32 *) (*(u8 **) (self->sprites + 0x1c) + 4) |= 1;
    }
    CCreateASim_Threads_DrawIcons(((u8 *) self));
    return ((u8 *) self);
}
