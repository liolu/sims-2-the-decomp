/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void Text_SetFont(s32 a, s32 b, s32 c);
void sprintf();
s32 Text_DrawLine(s32 a, s32 b, s32 c, void *d, s32 e);
void *Text_GetString(s32 a);
void Text_FormatGroupedNumber(void *a, s32 b);
void Text_SetFirstString(void *a);
void *Time_FormatDate(void *a, void *b, void *c);
extern u8 gLoadSave;
extern u8 data_ov008_0214ad4c;
extern u8 data_ov008_0214ad10;
extern u8 gSaveSlotsEnd;
extern u8 gSaveSlots;
extern u8 data_ov008_0214ad14;

/* Draws the line of save slot slot: number, Sim name, money, room and date, or text 0xB if the slot is empty. */
void ILoadSaveMenu_DrawSlot(ILoadSaveMenu *self, s32 slot) {
    u8 textBuffer[0x40];
    u8 *header;
    s32 slotY;

    slotY = *(s32 *) ((u8 *) &data_ov008_0214ad4c + slot * 8) >> 0xC;
    if (*(s32 *) ((u8 *) &gLoadSave + 0x9C) == slot) {
        Text_SetFont(4, 3, -1);
    } else {
        Text_SetFont(4, 0, -1);
    }
    sprintf(textBuffer, &data_ov008_0214ad10, slot + 1);
    self->textCursor = Text_DrawLine(self->textCursor, 0x16, slotY - 8, textBuffer, 1);
    Text_SetFont(3, 0, -1);
    if (*((u8 *) &gSaveSlotsEnd + slot) == 0) {
        self->textCursor = Text_DrawLine(self->textCursor, 0x48, slotY - 5, Text_GetString(0xB), 0);
        return;
    }
    header = (u8 *) &gSaveSlots + slot * 0x30;
    if (header[0x1C] != 0) {
        sprintf(textBuffer, header + 0x1C);
    } else {
        sprintf(textBuffer, &data_ov008_0214ad14);
    }
    self->textCursor = Text_DrawLine(self->textCursor, 0x30, slotY - 0xA, textBuffer, 0);
    Text_FormatGroupedNumber(textBuffer, *(s32 *) (header + 0x18));
    Text_SetFirstString(textBuffer);
    self->textCursor = Text_DrawLine(self->textCursor, 0x90, slotY - 0xA, Text_GetString(0x1C), 0);
    self->textCursor = Text_DrawLine(self->textCursor, 0x30, slotY + 3, Text_GetString(header[0x2C] + 0x43), 0);
    self->textCursor =
        Text_DrawLine(self->textCursor, 0x90, slotY + 3, Time_FormatDate(header + 0x14, textBuffer, Text_GetString(0x980)), 0);
}
