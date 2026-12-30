/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CCreateASimMenu_vtable;
extern u8 CCreateASim_Name_vtable;
extern u8 data_ov003_0214fa50;
extern void SpriteGroup_Ctor(void *, s32);
extern void Keyboard_Ctor(void *);
extern void SpriteGroup_AddFromTable(void *, void *, s32);
extern void CCreateASim_Name_UpdateSkinTone(void *, s32);
extern void Text_LoadInkPalettes(s32, s32, s32, s32, s32);

/* Constructor of the name, gender and skin tone page: prepares the touch keyboard at +0x14 and six sprites. */
void *CCreateASim_Name_Ctor(void *self, s32 menu) {
    u8 *r4            = (u8 *) self;
    *(void **) r4     = &CCreateASimMenu_vtable;
    *(s32 *) (r4 + 4) = menu;
    SpriteGroup_Ctor(r4 + 8, 0x20);
    *(void **) r4 = &CCreateASim_Name_vtable;
    Keyboard_Ctor(r4 + 0x14);
    *(u16 *) (r4 + 0x10) = 0;
    *(u16 *) (r4 + 0x12) = 0;
    SpriteGroup_AddFromTable(r4 + 8, &data_ov003_0214fa50, 6);
    {
        u8 *r1            = *(u8 **) (r4 + 8);
        u8 *r3            = *(u8 **) (r1 + 0x10);
        *(u32 *) (r3 + 4) = *(u32 *) (r3 + 4) & ~1;
    }
    {
        u8 *r2            = *(u8 **) (r4 + 8);
        u8 *r3            = *(u8 **) (r2 + 0x14);
        *(u32 *) (r3 + 4) = *(u32 *) (r3 + 4) & ~1;
    }
    {
        u8 *o = *(u8 *volatile *) (r4 + 4);
        u8 *t = *(u8 **) (r4 + 8);
        u8 *e = *(u8 **) (t + (*(u16 *) (o + 0x76) + 4) * 4);
        *(u32 *) (e + 4) |= 1;
    }
    CCreateASim_Name_UpdateSkinTone(r4, 1);
    Text_LoadInkPalettes(0x20, 1, 0x2E, 0x2E, 0);
    Text_LoadInkPalettes(0x20, 0x2E, 0x2E, 0x2E, 1);
    return r4;
}
