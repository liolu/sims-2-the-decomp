/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};
extern "C" {
M2C_UNK Palette_StopAnimation(void *);
M2C_UNK RomBin_Unload(s32);
M2C_UNK Mem_Delete(void *);
M2C_UNK SpriteGroup_Dtor(void *);
M2C_UNK Screen_DisableBlend(void *);
extern u8 gAutopsyOrgans[];

/* Closes the autopsy minigame: destroys organs, parasites, buttons, text and membrane mask, then unloads files
 * 0x221, 0x13A3 and 0x25. */
void CAlienAutopsy_Stop(u8 *menu) {
    u8 *self = menu;
    u32 i;
    s32 j;
    VA *sprite;
    void *anim;
    u8 *organ;
    u8 *slotPtr;
    Screen_DisableBlend(self);
    organ = self + 0x28;
    for (i = 0; i < 3; i++, organ += 0x10) {
        if (((OrganSlot *) organ)->organId != 5) {
            sprite = *(VA **) organ;
            if (sprite != 0) {
                if (sprite != 0) {
                    sprite->f1();
                }
                *(VA **) organ = 0;
            }
            if (((OrganSlot *) organ)->paletteAnim != 0) {
                RomBin_Unload(*(u16 *) (gAutopsyOrgans + (((OrganSlot *) organ)->organId << 5) + 0x18));
                anim = ((OrganSlot *) organ)->paletteAnim;
                if (anim != 0) {
                    Palette_StopAnimation(anim);
                    Mem_Delete(anim);
                }
                ((OrganSlot *) organ)->paletteAnim = 0;
            }
            if (((OrganSlot *) organ)->shapeMask != 0) {
                RomBin_Unload(*(u16 *) (gAutopsyOrgans + (((OrganSlot *) organ)->organId << 5) + 6));
                ((OrganSlot *) organ)->shapeMask = 0;
            }
            ((OrganSlot *) organ)->organId = 5;
        }
    }
    slotPtr = self;
    for (j = 0; j < 8; j++, slotPtr += 0x18) {
        sprite = *(VA **) (slotPtr + 0x58);
        if (sprite != 0) {
            if (sprite != 0) {
                sprite->f1();
            }
        }
    }
    RomBin_Unload(0x221);
    RomBin_Unload(0x13a3);
    RomBin_Unload(0x25);
    anim = *(void **) (self + 0xc000 + 0x9e4);
    if (anim != 0) {
        Palette_StopAnimation(anim);
        Mem_Delete(anim);
    }
    anim = *(void **) (self + 0x24);
    if (anim != 0) {
        SpriteGroup_Dtor(anim);
        Mem_Delete(anim);
    }
    sprite = *(VA **) (self + 0xc000 + 0x9e8);
    if (sprite != 0) {
        sprite->f1();
    }
    sprite = *(VA **) (self + 0xc000 + 0xa38);
    if (sprite == 0) {
        return;
    }
    if (sprite == 0) {
        return;
    }
    sprite->f1();
}
}
