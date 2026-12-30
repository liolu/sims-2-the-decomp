/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 x;
    s32 y;
} Vec;
typedef struct {
    u8 b[12];
} T12;

s32 CCreateASim_HitTest(u8 *a, s32 b, u8 *c, s32 d, s32 e, s32 f);
void Sound_Play(s32 a);
extern u8 data_ov003_02150bc8;
extern u32 *gState;

/* Finds the touched slot, or the current choice's slot if showCurrent is 1, and puts the frame there; refuses
 * locked slots (flag bit 0x40000 of the game state); returns -1 if none. */
s32 CCreateASim_Threads_UpdateCursor(CCreateASim_Threads *self, s32 showCurrent) {
    s32 fr[4];
    T12 slotPos;
    s32 slot;
    s32 d;
    u32 scroll;
    s32 selected;
    u32 category;
    s32 perRow;
    s32 t;
    u8 *cursor;
    s32 h16s;

    slotPos = *(T12 *) &data_ov003_02150bc8;
    slot    = CCreateASim_HitTest(self->menu, 6, slotPos.b, 0x28, 0x38, 0);
    if (showCurrent == 1) {
        category = self->category;
        perRow   = (u32) * (u16 *) (self->categories + category * 8 + 4) >> 1;
        selected = self->selectedItem;
        slot     = -1;
        if (selected < perRow) {
            scroll = self->scrollPos;
            if (selected >= scroll) {
                d = scroll - selected;
                if (d < 0) {
                    d = -d;
                }
                if (d <= 2) {
                    slot = selected - scroll;
                }
            }
        } else {
            h16s = self->scrollPos;
            d    = selected - perRow;
            if (d >= h16s) {
                t = h16s - d;
                if (t < 0) {
                    t = -t;
                }
                if (t <= 2) {
                    slot = d - h16s + 3;
                }
            }
        }
        if (slot == -1) {
            cursor = *(u8 **) (self->sprites + 0x20);
            *(u32 *) (cursor + 4) &= ~1;
        } else {
            cursor = *(u8 **) (self->sprites + 0x20);
            *(u32 *) (cursor + 4) |= 1;
        }
    }
    if (*(u16 *) (self->menu + 0x76) == 1) {
        if (self->category == 5) {
            if (slot > 3) {
                return -1;
            }
        }
    }
    if (*(volatile u16 *) ((u8 *) &self->category) == 2 && slot > 3) {
        if (slot < 3) {
            t = slot + self->scrollPos;
        } else {
            category = self->category;
            if (category <= 1) {
                perRow = (u32) * (u16 *) (self->categories + category * 8 + 4) >> 1;
            } else {
                perRow = (u32) * (u16 *) (self->categories + (category - 2) * 8 + 0x14) >> 1;
            }
            t = perRow + ((slot - 3) + self->scrollPos);
        }
        if (t > 8) {
            if ((**(u32 **) &gState & 0x40000) == 0) {
                return -1;
            }
        }
    }
    if (slot != -1) {
        if (showCurrent == 0) {
            Sound_Play(0x161);
        }
        cursor = *(u8 **) (self->sprites + 0x20);
        *(u32 *) (cursor + 4) |= 1;
        ((Vec *) &fr[0])->x                               = slotPos.b[slot * 2] << 12;
        ((Vec *) &fr[2])->x                               = ((Vec *) &fr[0])->x;
        *(s32 *) (*(u8 **) (self->sprites + 0x20) + 0x50) = ((Vec *) &fr[0])->x;
        ((Vec *) &fr[0])->y                               = slotPos.b[slot * 2 + 1] << 12;
        ((Vec *) &fr[2])->y                               = ((Vec *) &fr[0])->y;
        *(s32 *) (*(u8 **) (self->sprites + 0x20) + 0x54) = ((Vec *) &fr[0])->y;
    }
    return slot;
}
