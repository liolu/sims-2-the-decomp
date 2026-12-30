/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CCreateASim_HitTest(u8 *a, s32 b, u8 *c, s32 d, s32 e, s32 f);
void Sound_Play(s32 x);

/* Tests the accept and cancel buttons of the last page; records the choice at +0x11 (1 accept, 2 cancel) and shows
 * the pressed button. */
s32 CCreateASim_Confirm_CheckButtons(CCreateASim_Confirm *self) {
    u8 corners[16] = {0};
    s32 button;
    s32 slot;
    u32 *sprite;

    corners[0] = (u8) ((*(s32 *) (*(u8 **) ((u8 *) self->sprites + 0x10) + 0x50) >> 12) - 16);
    corners[1] = (u8) ((*(s32 *) (*(u8 **) ((u8 *) self->sprites + 0x10) + 0x54) >> 12) - 16);
    corners[2] = (u8) ((*(s32 *) (*(u8 **) ((u8 *) self->sprites + 0x14) + 0x50) >> 12) - 16);
    corners[3] = (u8) ((*(s32 *) (*(u8 **) ((u8 *) self->sprites + 0x14) + 0x54) >> 12) - 16);
    button     = CCreateASim_HitTest((u8 *) self->menu, 8, corners, 0x20, 0x20, 0);
    if (button != -1) {
        if (button == 0) {
            self->choice = 1;
            Sound_Play(0x159);
        } else {
            self->choice = 2;
            Sound_Play(0x160);
        }
        slot   = button + 4;
        sprite = (u32 *) ((u32 *) self->sprites)[slot];
        sprite[1] &= ~1u;
        slot   = button + 6;
        sprite = (u32 *) ((u32 *) self->sprites)[slot];
        sprite[1] |= 1;
    }
    return button;
}
