/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetResource(void *, void *);
M2C_UNK Text_ClearMapRow(M2C_UNK, M2C_UNK, M2C_UNK);
s32 Text_DrawLine(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK Text_SetFont(M2C_UNK, M2C_UNK, M2C_UNK);
s32 Text_GetString(s32);
M2C_UNK GPMenu_CTabPockets_LoadItems();
extern M2C_UNK gActionButtonImages;

/* Reloads the pocket items, cancels the selection (+0x74 = -1), clears the texts and puts the two action buttons
 * back to idle. */
void GPMenu_CTabPockets_Refresh(GPMenu_CTabPockets *self) {
    void *frame;
    void *button0;
    void *button1;

    GPMenu_CTabPockets_LoadItems();
    self->selectedItem = -1;
    Text_ClearMapRow(4, 1, 0x1B);
    Text_ClearMapRow(4, 2, 0x1B);
    Text_ClearMapRow(4, 4, 0x1B);
    Text_ClearMapRow(4, 5, 0x1B);
    Text_ClearMapRow(4, 6, 0x1F);
    Text_ClearMapRow(4, 7, 0x1F);
    Text_ClearMapRow(4, 8, 0x1F);
    Text_SetFont(3, 0, 0);
    self->nextTextTile = Text_DrawLine(1, 0x80, 0xB, Text_GetString(0x72C), 1);
    Text_SetFont(0, 0, -1);
    frame                      = self->itemFrame;
    M2C_FIELD(frame, s32 *, 4) = (s32) (M2C_FIELD(frame, s32 *, 4) & ~1);
    button0                    = self->useButton;
    if (M2C_FIELD(button0, u8 *, 0x94) != 0) {
        M2C_FIELD(button0, s32 *, 0x14) = (s32) ((M2C_FIELD(button0, s32 *, 0x14) & ~0xF000) | 0x1000);
        CActorSprite_SetResource(button0, (u8 *) &gActionButtonImages + (((M2C_FIELD(button0, u16 *, 0xA) * 2) + 2) * 8));
        M2C_FIELD(button0, u8 *, 0x94) = 0U;
    }
    button1 = self->discardButton;
    if (M2C_FIELD(button1, u8 *, 0x94) == 0) {
        return;
    }
    M2C_FIELD(button1, s32 *, 0x14) = (s32) ((M2C_FIELD(button1, s32 *, 0x14) & ~0xF000) | 0x1000);
    CActorSprite_SetResource(button1, (u8 *) &gActionButtonImages + (((M2C_FIELD(button1, u16 *, 0xA) * 2) + 2) * 8));
    M2C_FIELD(button1, u8 *, 0x94) = 0U;
}
