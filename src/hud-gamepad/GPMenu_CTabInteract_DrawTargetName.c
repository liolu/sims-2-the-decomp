/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK Text_SetSecondString();
M2C_UNK Text_SetFirstString();
M2C_UNK Text_ClearMapRow(M2C_UNK, s32, M2C_UNK);
s32 Text_DrawLine(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
s32 Text_GetString(u16);

/* Writes the tab title: "Interact" (0x72B) alone, or with the name of the target read from its definition (+8). */
void GPMenu_CTabInteract_DrawTargetName(GPMenu_CTabInteract *self) {
    s32 rowIndex;
    void **interactable;
    void *target;

    Text_ClearMapRow(5, 2, 0x1A);
    Text_ClearMapRow(5, 3, 0x1A);
    rowIndex = 0;
    do {
        Text_ClearMapRow(0xD, rowIndex + 8, 0x24);
        rowIndex += 1;
    } while (rowIndex < 6);
    if (self->currentTarget == NULL) {
        self->nextTextTile = Text_DrawLine(1, 0x80, 0x10, Text_GetString(0x72BU), 1);
        return;
    }
    Text_GetString(0x72BU);
    Text_SetFirstString();
    target       = self->currentTarget;
    interactable = M2C_FIELD(M2C_FIELD(target, void **, 0), void ***, 0x130);
    if ((interactable == NULL) || (M2C_FIELD(target, s32 *, 4) == 2)) {
        Text_GetString(0x141U);
        Text_SetSecondString();
    } else {
        Text_GetString(M2C_FIELD(M2C_FIELD(*interactable, void *(**) (), 0x1C)(interactable), u16 *, 8));
        Text_SetSecondString();
    }
    self->nextTextTile = Text_DrawLine(1, 0x80, 0x10, Text_GetString(0x730U), 1);
}
