/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CCreateASim_HitTest(void *, s32, s8 *, s32, s32, s32);
void CCreateASim_SetGender(void *, s32);
void CCreateASim_Name_UpdateSkinTone(void *, s32);

/* Handles the two gender buttons of the first page; changes the displayed Sim, moves the skin tone frame and
 * returns 1 on change. */
s32 CCreateASim_Name_UpdateGender(void *self) {
    s8 corners[4];
    s32 changed = 0;
    s32 button;
    s32 gender;
    u8 *p = (u8 *) self;

    corners[0] = (s8) (*(s32 *) (*(u8 **) (*(u8 **) (p + 8) + 0x10) + 0x50) >> 12);
    corners[1] = (s8) (*(s32 *) (*(u8 **) (*(u8 **) (p + 8) + 0x10) + 0x54) >> 12);
    corners[2] = (s8) (*(s32 *) (*(u8 **) (*(u8 **) (p + 8) + 0x14) + 0x50) >> 12);
    corners[3] = (s8) (*(s32 *) (*(u8 **) (*(u8 **) (p + 8) + 0x14) + 0x54) >> 12);
    button     = CCreateASim_HitTest(*(void **) (p + 4), 2, corners, 0x24, 0x24, 1);
    if (button != -1) {
        gender = *(u16 *) (*(u8 **) (p + 4) + 0x76);
        if (button != gender) {
            u8 *sprite = *(u8 **) (*(u8 **) (p + 8) + (gender + 4) * 4);
            *(u32 *) (sprite + 4) &= ~1;
            CCreateASim_SetGender(*(void **) (p + 4), button);
            gender = *(u16 *) (*(u8 **) (p + 4) + 0x76);
            sprite = *(u8 **) (*(u8 **) (p + 8) + (gender + 4) * 4);
            *(u32 *) (sprite + 4) |= 1;
            CCreateASim_Name_UpdateSkinTone(self, 1);
            changed = 1;
        }
    }
    return changed;
}
