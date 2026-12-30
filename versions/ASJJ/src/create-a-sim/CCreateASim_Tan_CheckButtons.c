/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CCreateASim_HitTest(void *, s32, s8 *, s32, s32, s32);
void Sound_Play(s32);

/* Tests the accept and cancel buttons of the tan page; choice recorded at +0x12 (1 accept, 2 cancel). Returns the
 * index or -1. */
s32 CCreateASim_Tan_CheckButtons(CCreateASim_Tan *self) {
    s8 corners[4];
    s32 button;

    corners[0] = (s8) ((*(s32 *) (*(u8 **) (self->sprites) + 0x50) >> 12) - 16);
    corners[1] = (s8) ((*(s32 *) (*(u8 **) (self->sprites) + 0x54) >> 12) - 16);
    corners[2] = (s8) ((*(s32 *) (*(u8 **) (self->sprites + 4) + 0x50) >> 12) - 16);
    corners[3] = (s8) ((*(s32 *) (*(u8 **) (self->sprites + 4) + 0x54) >> 12) - 16);
    button     = CCreateASim_HitTest(self->menu, 2, corners, 32, 32, 0);
    if (button != -1) {
        if (button == 0) {
            Sound_Play(0x159);
            self->choice = 1;
        } else {
            Sound_Play(0x160);
            self->choice = 2;
        }
        {
            *(s32 *) (*(u8 **) (self->sprites + button * 4) + 4) &= ~1;
            *(s32 *) (*(u8 **) (self->sprites + (button + 2) * 4) + 4) |= 1;
        }
    }
    return button;
}
