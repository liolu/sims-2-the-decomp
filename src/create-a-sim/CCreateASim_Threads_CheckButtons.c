/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CCreateASim_HitTest(s32 a, s32 b, u8 *c, s32 d, s32 e, s32 f);
void Sound_Play(s32);

/* Tests the accept and cancel buttons of the clothes page opened from the wardrobe; choice recorded at +0x1F (1
 * accept, 2 cancel). */
s32 CCreateASim_Threads_CheckButtons(CCreateASim_Threads *self) {
    u8 corners[4];
    s32 button;
    u8 *sprites;
    s32 slot;
    u8 *sprite;

    corners[0] = (*(s32 *) (*(u8 **) (self->sprites + 0x3c) + 0x50) >> 12) - 16;
    corners[1] = (*(s32 *) (*(u8 **) (self->sprites + 0x3c) + 0x54) >> 12) - 16;
    corners[2] = (*(s32 *) (*(u8 **) (self->sprites + 0x40) + 0x50) >> 12) - 16;
    corners[3] = (*(s32 *) (*(u8 **) (self->sprites + 0x40) + 0x54) >> 12) - 16;
    button     = CCreateASim_HitTest((s32) self->menu, 2, corners, 32, 32, 0);
    if (button != -1) {
        if (button == 0) {
            Sound_Play(0x159);
            self->choice = 1;
        } else {
            Sound_Play(0x160);
            self->choice = 2;
        }
        {
            sprites = self->sprites;
            slot    = button + 15;
            sprite  = ((u8 **) sprites)[slot];
            *(s32 *) (sprite + 4) &= ~1;
            sprites = self->sprites;
            slot    = button + 17;
            sprite  = ((u8 **) sprites)[slot];
            *(s32 *) (sprite + 4) |= 1;
        }
    }
    return button;
}
