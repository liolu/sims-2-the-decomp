/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s32 Random_GetRange(s32, s32);
s32 Text_DrawLine(s32, s32, s32, M2C_UNK, s32);
M2C_UNK Text_SetFont(s32, s32, M2C_UNK);
s32 Text_GetString(s32);
s32 Npc_IsHotelGuest(s32, u32);
M2C_UNK Npc_SetMood(s32, M2C_UNK, M2C_UNK);
M2C_UNK sprintf(M2C_UNK, M2C_UNK *, s32);
M2C_UNK strcpy(M2C_UNK, s32);
extern M2C_UNK data_02131ddc;
extern s32 gState;

/* Page 7: lists the hotel guests and the NPCs met (bit 0 of +0x14). Confirm calls the friend, or makes a prank
 * call: one chance in two to make the NPC angry. */
void CCellphoneMenu_UpdateContacts(CCellphoneMenu *self, s32 *textY, M2C_UNK textBuf) {
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 sp4;
    s32 npcState;
    s32 npcRecord;
    s8 temp_r0_3;
    s8 temp_r0_4;
    s8 temp_r1_3;
    s8 temp_r1_4;
    s8 temp_r1_5;
    s8 scrollTop;
    u32 npcIndex;
    u8 row;
    u8 npcId;
    u8 temp_r2;
    u8 temp_r2_2;
    u8 temp_r2_3;
    u8 slot;

    if (self->redraw != 0) {
        slot            = 0;
        self->listCount = 0U;
        spC             = 0;
        sp4             = 0;
        sp8             = 5;
        sp10            = 0x80;
        do {
            npcId = M2C_FIELD((gState + 0x2BC0 + (slot * 8)), u8 *, 4);
            if ((npcId != 0x3F) && (M2C_FIELD(((npcId * 0x2C) + gState), s32 *, 0x21EC) == 5)) {
                row       = self->listCount;
                scrollTop = self->scrollTop;
                if (((s32) (scrollTop - row) <= 0) && ((s32) (row - scrollTop) < 4)) {
                    if (row == self->cursor) {
                        self->selectedNpcId = (u32) npcId;
                        self->selectedSlot  = slot;
                        Text_SetFont(6, sp4, -1);
                    } else {
                        Text_SetFont(sp8, spC, -1);
                    }
                    strcpy(textBuf, Text_GetString(M2C_FIELD((gState + (slot * 8)), u8 *, 0x2BC4) + 0x143));
                    *textY = Text_DrawLine(*textY, sp10, ((self->listCount - self->scrollTop) * 0x14) + 0x2E, textBuf, 1);
                }
                self->listCount = (u8) (self->listCount + 1);
            }
            slot += 1;
        } while ((u32) slot < 5U);
        npcIndex = 0;
        sp18     = 5;
        sp1C     = 0;
        sp14     = 0;
        sp20     = 0x80;
        do {
            if (Npc_IsHotelGuest(gState + 0x21DC, npcIndex) == 0) {
                npcRecord = (npcIndex * 0x2C) + (gState + 0x21DC);
                if (M2C_FIELD(npcRecord, s32 *, 0x14) & 1) {
                    npcState = M2C_FIELD(npcRecord, s32 *, 0x10);
                    if ((npcState != 7) && (npcState != 8) && (npcState != 9)) {
                        temp_r2   = self->listCount;
                        temp_r1_3 = self->scrollTop;
                        if (((s32) (temp_r1_3 - temp_r2) <= 0) && ((s32) (temp_r2 - temp_r1_3) < 4)) {
                            if (temp_r2 == self->cursor) {
                                self->selectedNpcId = npcIndex;
                                self->selectedSlot  = (u8) npcIndex;
                                Text_SetFont(6, sp14, -1);
                            } else {
                                Text_SetFont(sp18, sp1C, -1);
                            }
                            strcpy(textBuf, Text_GetString(npcIndex + 0x143));
                            *textY =
                                Text_DrawLine(*textY, sp20, ((self->listCount - self->scrollTop) * 0x14) + 0x2E, textBuf, 1);
                        }
                        self->listCount = (u8) (self->listCount + 1);
                    }
                }
            }
            npcIndex = (u32) (u16) (npcIndex + 1);
        } while (npcIndex <= 0x17U);
        temp_r2_2 = self->listCount;
        temp_r1_4 = self->scrollTop;
        if (((s32) (temp_r1_4 - temp_r2_2) <= 0) && ((s32) (temp_r2_2 - temp_r1_4) < 4)) {
            if (temp_r2_2 == self->cursor) {
                self->selectedNpcId = 0x3FU;
                Text_SetFont(6, 0, -1);
            } else {
                Text_SetFont(5, 0, -1);
            }
            sprintf(textBuf, &data_02131ddc, Text_GetString(0x816));
            *textY = Text_DrawLine(*textY, 0x80, ((self->listCount - self->scrollTop) * 0x14) + 0x2E, textBuf, 1);
        }
        if ((s32) self->cursor > 0) {
            self->showUpArrow = 1;
        } else {
            self->showUpArrow = 0;
        }
        if ((s32) self->cursor < (s32) self->listCount) {
            self->showDownArrow = 1;
        } else {
            self->showDownArrow = 0;
        }
    }
    if (self->okPressed != 0) {
        if (self->cursor == self->listCount) {
            self->page = 5;
        } else {
            self->contactNpcId = (u16) self->selectedNpcId;
            if (self->prankMode == 1) {
                self->page        = 8;
                self->prankTextId = 0x831;
                if ((u8) Random_GetRange(0, 1) == 1) {
                    self->prankTextId = (s32) Random_GetRange(0x831, 0x834);
                } else {
                    self->prankTextId = (s32) Random_GetRange(0x837, 0x83A);
                    Npc_SetMood((M2C_FIELD(((void *) self), u16 *, 0x864) * 0x2C) + (gState + 0x21DC), 1, 0);
                }
            } else {
                self->page = 9;
            }
        }
    }
    if (self->downPressed != 0) {
        self->cursor = (s8) (self->cursor + 1);
        temp_r2_3    = self->listCount;
        if ((s32) self->cursor >= (s32) (temp_r2_3 + 1)) {
            self->cursor = (s8) temp_r2_3;
        }
        if ((s32) self->cursor > (s32) (self->scrollTop + 3)) {
            self->scrollTop++;
        }
        return;
    }
    if (self->upPressed == 0) {
        return;
    }
    self->cursor = (s8) (self->cursor - 1);
    temp_r1_5    = self->cursor;
    if (((s32) temp_r1_5 >= (s32) (self->listCount + 1)) || ((s32) temp_r1_5 < 0)) {
        self->cursor = 0;
    }
    if ((s32) self->cursor < (s32) self->scrollTop) {
        self->scrollTop--;
    }
}
