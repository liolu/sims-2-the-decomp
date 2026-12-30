/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Text_RestoreFont();
M2C_UNK Text_SaveFont();
M2C_UNK Text_ClearMapRow(M2C_UNK, s32, M2C_UNK);
s32 Text_DrawLine(s32, M2C_UNK, M2C_UNK, s32, s32);
s32 Text_DrawWrapped(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK Text_SetLineHeight(M2C_UNK);
M2C_UNK Text_SetFont(M2C_UNK, M2C_UNK, M2C_UNK);
s32 Text_GetString(s32);
M2C_UNK GPMenu_CCore_SetPortrait(s32, u16, u16);
s32 Npc_GetName(s32);
void *ObjectDef_GetNpc(s32);
extern GameState *gState;

/* Shows the selected character (+0x24): picture, mood (text 0xB8 + byte +0x1A), relationship (0xC0 + mood x 7 +
 * byte +0x1B), name, description and secret button. */
void GPMenu_CTabRelations_ShowNpc(GPMenu_CTabRelations *self) {
    s32 selected;
    s32 npcFlags;
    s32 npcRecord;
    s32 textTile3;
    s32 textTile;
    s32 textTile2;
    s32 palette;
    s32 row;
    s32 row2;
    s32 row3;
    void *hiddenButton;
    void *portrait;
    void *shownButton;
    void *button;

    selected = self->selectedIndex;
    if (selected < 0) {
        return;
    }
    self->selectedNpcId = (s32) M2C_FIELD(M2C_FIELD(((u8 *) self + (selected * 4)), void **, 0x2C), u16 *, 0x18);
    portrait            = ObjectDef_GetNpc(self->selectedNpcId);
    npcRecord           = (M2C_FIELD(((void *) self), s32 *, 0x28) * 0x2C) + (((s32) gState) + 0x21E4);
    GPMenu_CCore_SetPortrait(self->core, M2C_FIELD(portrait, u16 *, 0xA), M2C_FIELD(portrait, u16 *, 0xC));
    npcFlags = M2C_FIELD(npcRecord, s32 *, 0x14);
    if (npcFlags & 2) {
        button = self->secretButton;
        if (npcFlags & 4) {
            palette = 1;
        } else {
            palette = 7;
        }
        M2C_FIELD(button, s32 *, 4) = (s32) (M2C_FIELD(button, s32 *, 4) | 1);
        shownButton                 = self->secretButton;
        M2C_FIELD(shownButton, s32 *, 0x14) =
            (s32) ((M2C_FIELD(shownButton, s32 *, 0x14) & ~0xF000) | ((palette & 0xF) << 0xC));
    } else {
        hiddenButton                      = self->secretButton;
        M2C_FIELD(hiddenButton, s32 *, 4) = (s32) (M2C_FIELD(hiddenButton, s32 *, 4) & ~1);
    }
    row = 8;
    do {
        Text_ClearMapRow(0x14, row, 0x1F);
        row += 1;
    } while (row < 0xB);
    row2 = 0xD;
    do {
        Text_ClearMapRow(0x14, row2, 0x1F);
        row2 += 1;
    } while (row2 < 0x10);
    row3 = 0x10;
    do {
        Text_ClearMapRow(0xA, row3, 0x1F);
        row3 += 1;
    } while (row3 < 0x17);
    textTile = Text_DrawLine(self->nextTextTile, 0xCC, 0x48, Text_GetString(M2C_FIELD(npcRecord, u8 *, 0x1A) + 0xB8), 1);
    textTile2 =
        Text_DrawLine(textTile, 0xCC, 0x6F,
                      Text_GetString(M2C_FIELD(npcRecord, u8 *, 0x1B) + ((M2C_FIELD(npcRecord, u8 *, 0x1A) * 7) + 0xC0)), 1);
    Text_SaveFont();
    Text_SetFont(3, 0, -1);
    Text_SetLineHeight(0xD);
    textTile3 = Text_DrawWrapped(textTile2, 0x53, 0x83, 0x9D, Npc_GetName(npcRecord), 0);
    Text_DrawWrapped(textTile3, 0x53, 0x90, 0x9D, Text_GetString(self->selectedNpcId + 0x185), 0);
    Text_RestoreFont();
}
