/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CCreateASim_HitTest(u8 *, s32, u8 *, s32, s32, s32);
void CCreateASim_Hair_DrawStyles(u8 *);
void CCreateASim_Hair_UpdateSelection(u8 *, s32, s32);
void CActorSprite_SetFrame(u8 *, s32);

/* Handles the two hairstyle scroll arrows (page +0x38 from 0 to 7), redraws the icons and moves or hides the
 * frame. Returns 1 if scrolled. */
s32 CCreateASim_Hair_UpdateArrows(CCreateASim_Hair *self) {
    u8 corners[4];
    s32 scrolled;
    s32 arrow;
    s32 cell;
    s32 slot;
    s32 zoneHeight;
    s32 playSound;
    u8 *sprite;

    zoneHeight = 0x48;
    playSound  = 1;
    corners[0] = (u8) ((*(s32 *) (*(u8 **) (self->sprites + 8) + 0x50) >> 12) - 0x14);
    corners[1] = (u8) (*(s32 *) (*(u8 **) (self->sprites + 8) + 0x54) >> 12);
    corners[2] = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0xc) + 0x50) >> 12);
    corners[3] = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0xc) + 0x54) >> 12);
    scrolled   = 0;
    arrow      = CCreateASim_HitTest(self->menu, 2, corners, 0x14, zoneHeight, playSound);
    if (arrow != -1) {
        slot = arrow + 2;
        if ((*(u32 *) (((u8 **) self->sprites)[slot] + 4) & 1) == 1) {
            if (arrow == 0) {
                if (self->scrollPos != 0) {
                    self->scrollPos = self->scrollPos - 1;
                }
            } else {
                if (self->scrollPos < 7) {
                    self->scrollPos = self->scrollPos + 1;
                }
            }
            sprite = *(u8 **) (self->sprites + 8);
            *(u32 *) (sprite + 4) &= ~1;
            sprite = *(u8 **) (self->sprites + 0xc);
            *(u32 *) (sprite + 4) &= ~1;
            if (self->scrollPos != 0) {
                sprite = *(u8 **) (self->sprites + 8);
                *(u32 *) (sprite + 4) |= 1;
            }
            if (self->scrollPos < 7) {
                sprite = *(u8 **) (self->sprites + 0xc);
                *(u32 *) (sprite + 4) |= 1;
            }
            CActorSprite_SetFrame(((u8 **) self->sprites)[slot], 1);
            *(u16 *) ((u8 *) self + arrow * 2 + 0x40) = 0x14;
            CCreateASim_Hair_DrawStyles(((u8 *) self));
            arrow = 1;
            cell  = (s16) (self->selectedStyle - self->scrollPos);
            if (self->selectedCell >= 2) {
                cell  = (s16) (self->selectedStyle - 9 - self->scrollPos);
                arrow = 0;
            }
            if (cell > 1 || cell < 0) {
                sprite = *(u8 **) (self->sprites + 4);
                *(u32 *) (sprite + 4) &= ~1;
            } else {
                if (arrow == 0) {
                    cell = (s16) (cell + 2);
                }
                CCreateASim_Hair_UpdateSelection(((u8 *) self), 1, cell);
                sprite = *(u8 **) (self->sprites + 4);
                *(u32 *) (sprite + 4) |= 1;
            }
            scrolled = 1;
        }
    }
    return scrolled;
}
