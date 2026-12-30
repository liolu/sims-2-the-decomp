/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CCreateASim_HitTest(void *, s32, s8 *, s32, s32, s32);
void Sound_Play(s32);

/* Tests the accept and cancel buttons of the hair page opened from the mirror; choice recorded at +0x48 (1 accept,
 * 2 cancel). Returns the index or -1. */
s32 CCreateASim_Hair_CheckButtons(void *self) {
    s8 corners[4];
    u8 *p = (u8 *) self;
    s32 button;
    s32 idx;
    u8 *sprites;

    corners[0] = (s8) ((*(s32 *) (*(u8 **) (*(u8 **) (p + 8) + 0x20) + 0x50) >> 12) - 16);
    corners[1] = (s8) ((*(s32 *) (*(u8 **) (*(u8 **) (p + 8) + 0x20) + 0x54) >> 12) - 16);
    corners[2] = (s8) ((*(s32 *) (*(u8 **) (*(u8 **) (p + 8) + 0x24) + 0x50) >> 12) - 16);
    corners[3] = (s8) ((*(s32 *) (*(u8 **) (*(u8 **) (p + 8) + 0x24) + 0x54) >> 12) - 16);
    button     = CCreateASim_HitTest(*(void **) (p + 4), 2, corners, 0x20, 0x20, 0);
    if (button != -1) {
        if (button == 0) {
            Sound_Play(0x159);
            *(p + 0x48) = 1;
        } else {
            Sound_Play(0x160);
            *(p + 0x48) = 2;
        }
        idx     = button;
        sprites = *(u8 **) (p + 8);
        {
            u8 *e = *(u8 **) (sprites + (idx + 8) * 4);
            *(u32 *) (e + 4) &= ~1;
        }
        {
            u8 *e = *(u8 **) (*(u8 **) (p + 8) + (idx + 10) * 4);
            *(u32 *) (e + 4) |= 1;
        }
    }
    return button;
}
