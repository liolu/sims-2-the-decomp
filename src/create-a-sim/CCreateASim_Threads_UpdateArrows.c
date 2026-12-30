/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CCreateASim_HitTest(u8 *, s32, u8 *, s32, s32, s32);
void CActorSprite_SetFrame(u8 *, s32);
void Sound_Play(s32);
void CCreateASim_Threads_DrawIcons(u8 *);
void CCreateASim_Threads_UpdateCursor(u8 *, s32);

/* Handles the clothing scroll arrows (+0x16), remembers the position per sex and category and redraws icons and
 * frame; returns 1 if it scrolled. */
s32 CCreateASim_Threads_UpdateArrows(CCreateASim_Threads *self) {
    u8 arrowPos[4];
    s32 scrolled = 0;
    s32 arrow;
    s32 spriteIndex;
    u8 *b;
    u8 *e;
    u32 sex, i;

    arrowPos[0] = (u8) ((*(s32 *) (*(u8 **) (self->sprites + 0x18) + 0x50) >> 12) - 0x10);
    arrowPos[1] = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x18) + 0x54) >> 12);
    arrowPos[2] = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x1C) + 0x50) >> 12);
    arrowPos[3] = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x1C) + 0x54) >> 12);
    arrow       = CCreateASim_HitTest(self->menu, 2, arrowPos, 0x10, 0x48, 0);
    if (arrow != -1) {
        spriteIndex = arrow + 6;
        if ((*(s32 *) (((u32 *) self->sprites)[spriteIndex] + 4) & 1) == 1) {
            Sound_Play(0x161);
            CActorSprite_SetFrame(((u8 **) self->sprites)[spriteIndex], 1);
            *(u16 *) ((u8 *) self + arrow * 2 + 0x1A) = 0x14;
            if (arrow == 0) {
                if (self->scrollPos != 0) {
                    self->scrollPos -= 1;
                }
            } else {
                e = self->categories + self->category * 8;
                if ((s32) * (u16 *) &self->scrollPos < (s32) ((u32) * (u16 *) (e + 4) >> 1) - 3) {
                    self->scrollPos += 1;
                }
            }
            b               = self->menu;
            sex             = *(u16 *) (b + 0x76);
            i               = self->category;
            b               = b + sex * 12;
            b[i * 2 + 0x28] = self->scrollPos;
            b               = *(u8 **) (self->sprites + 0x18);
            *(s32 *) (b + 4) &= ~1;
            b = *(u8 **) (self->sprites + 0x1C);
            *(s32 *) (b + 4) &= ~1;
            if (self->scrollPos != 0) {
                b = *(u8 **) (self->sprites + 0x18);
                *(s32 *) (b + 4) |= 1;
            }
            e = self->categories + self->category * 8;
            if ((s32) * (u16 *) &self->scrollPos < (s32) ((u32) * (u16 *) (e + 4) >> 1) - 3) {
                b = *(u8 **) (self->sprites + 0x1C);
                *(s32 *) (b + 4) |= 1;
            }
            CCreateASim_Threads_DrawIcons(((u8 *) self));
            CCreateASim_Threads_UpdateCursor(((u8 *) self), 1);
            scrolled = 1;
        }
    }
    return scrolled;
}
