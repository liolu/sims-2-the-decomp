/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CCreateASim_HitTest(u8 *, s32, u8 *, s32, s32, s32);
void CActorSprite_SetFrame(s32, s32);
void CCreateASim_Threads_UpdateCursor(u8 *, s32);
void CCreateASim_Threads_DrawIcons(u8 *);
void CCreateASim_Threads_ApplyItem(u8 *, s32);

/* Handles the six clothing category buttons (0 top, 1 bottom, 2 to 5 outfits): reloads scroll, icons and frame,
 * then applies the remembered choice. */
s32 CCreateASim_Threads_UpdateCategory(CCreateASim_Threads *self) {
    u8 buttonPos[12];
    s32 category;
    s32 changed;
    u8 *ctx;
    u8 *a8;
    u8 *p18;
    u8 *p1c;
    u8 *q;

    changed       = 0;
    buttonPos[0]  = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x00) + 0x50) >> 12);
    buttonPos[1]  = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x00) + 0x54) >> 12);
    buttonPos[2]  = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x04) + 0x50) >> 12);
    buttonPos[3]  = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x04) + 0x54) >> 12);
    buttonPos[4]  = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x08) + 0x50) >> 12);
    buttonPos[5]  = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x08) + 0x54) >> 12);
    buttonPos[6]  = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x0C) + 0x50) >> 12);
    buttonPos[7]  = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x0C) + 0x54) >> 12);
    buttonPos[8]  = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x10) + 0x50) >> 12);
    buttonPos[9]  = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x10) + 0x54) >> 12);
    buttonPos[10] = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x14) + 0x50) >> 12);
    buttonPos[11] = (u8) (*(s32 *) (*(u8 **) (self->sprites + 0x14) + 0x54) >> 12);
    category      = CCreateASim_HitTest(self->menu, 6, buttonPos, 0x20, 0x20, 1);
    if (category != -1 && category != self->category) {
        CActorSprite_SetFrame(((s32 *) self->sprites)[self->category], changed);
        self->category = (u16) category;
        CActorSprite_SetFrame(((s32 *) self->sprites)[self->category], 1);
        *(u8 *) (self->menu + 0x40) = (u8) category;
        if (category < 4) {
            self->unk_21 = (u8) category;
        }
        ctx                = self->menu;
        self->scrollPos    = (ctx + *(u16 *) (ctx + 0x76) * 12 + self->category * 2)[0x28];
        ctx                = self->menu;
        self->selectedItem = (ctx + *(u16 *) (ctx + 0x76) * 12 + self->category * 2)[0x29];
        a8                 = self->sprites;
        p18                = *(u8 **) (a8 + 0x18);
        *(s32 *) (p18 + 4) &= ~1;
        p1c = *(u8 **) (self->sprites + 0x1C);
        *(s32 *) (p1c + 4) &= ~1;
        if (self->scrollPos != 0) {
            p18 = *(u8 **) (self->sprites + 0x18);
            *(s32 *) (p18 + 4) |= 1;
        }
        q = self->categories;
        if ((s32) * (u16 *) &self->scrollPos < (s32) ((u32) * (u16 *) (q + self->category * 8 + 4) >> 1) - 3) {
            p1c = *(u8 **) (self->sprites + 0x1C);
            *(s32 *) (p1c + 4) |= 1;
        }
        CCreateASim_Threads_UpdateCursor(((u8 *) self), 1);
        CCreateASim_Threads_DrawIcons(((u8 *) self));
        ctx = self->menu;
        CCreateASim_Threads_ApplyItem(((u8 *) self),
                                      (ctx + *(u16 *) (ctx + 0x76) * 12 + *(u16 *) (((u8 *) self) + 0x14) * 2)[0x29]);
        changed = 1;
    }
    return changed;
}
