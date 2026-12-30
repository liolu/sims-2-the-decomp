/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s32 Text_DrawLine(s32, M2C_UNK, s32, u8 *, s32);
s32 Text_DrawNextLine(s32, s32, s32, M2C_UNK, u8 **, s32, s32 *);
u8 *Text_FindLineBreak(u8 *, M2C_UNK);
M2C_UNK Text_SetFont(s32, M2C_UNK, M2C_UNK);
u8 *Text_GetString(s32);
M2C_UNK Npc_GetVoiceSound(s32, M2C_UNK);
s32 Sound_IsPlaying(s32);
s32 Sound_Play();
M2C_UNK sprintf(u8 *, M2C_UNK *, u8 *);
M2C_UNK strcpy(u8 *, u8 *);
extern M2C_UNK data_02131a0c;
extern u8 data_0213df44;
extern GameState *gState;

/* Page 8: shows the answer of NPC +0x864 to a prank call (text +0x868) and plays their voice, then goes back to
 * the contact list. */
void CCellphoneMenu_UpdatePrankReply(CCellphoneMenu *self, s32 *textY, u8 *textBuf) {
    s32 charLimit;
    u8 *cursor;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    u8 *text;
    s8 temp_r0;
    s8 temp_r0_2;
    s8 temp_r0_3;
    s8 temp_r1;
    s8 temp_r1_2;
    s8 temp_r1_3;
    u8 *scan;
    u8 *lineStart;
    u8 lineCount;

    text = textBuf;
    if (self->redraw != 0) {
        temp_r0 = self->scrollTop;
        if (((s32) temp_r0 <= 0) && ((s32) temp_r0 < 4)) {
            if (self->cursor == 0) {
                Text_SetFont(6, 0, -1);
            } else {
                Text_SetFont(5, 0, -1);
            }
            strcpy(text, Text_GetString(self->contactNpcId + 0x143));
            *textY = Text_DrawLine(*textY, 0x80, ((0 - self->scrollTop) * 0x14) + 0x2E, text, 1);
        }
        charLimit = 0x7FFFFFFF;
        scan      = Text_GetString(self->prankTextId);
        while ((scan != NULL) && (*scan != 0)) {
            scan = Text_FindLineBreak(scan, 0xAA);
        }
        strcpy(text, Text_GetString(self->prankTextId));
        lineStart = text;
        lineCount = 1;
        if (*text != 0) {
            sp10 = 5;
            sp14 = 1;
            sp18 = 0x80;
            do {
                temp_r1 = self->scrollTop;
                if (((s32) (temp_r1 - lineCount) <= 0) && ((s32) (lineCount - temp_r1) < 4)) {
                    if (self->cursor == lineCount) {
                        Text_SetFont(6, 0, -1);
                    } else {
                        Text_SetFont(sp10, 0, -1);
                    }
                    cursor    = lineStart;
                    *textY    = Text_DrawNextLine(*textY, sp18, ((lineCount - self->scrollTop) * 0x14) + 0x2E, 0xAA, &cursor,
                                                  sp14, &charLimit);
                    lineStart = cursor;
                } else {
                    lineStart = Text_FindLineBreak(lineStart, 0xAA);
                }
                lineCount += 1;
            } while (*lineStart != 0);
        }
        data_0213df44 = lineCount;
        if ((self->voicePending != 0) && (Sound_IsPlaying(self->voiceHandle) == 0)) {
            Npc_GetVoiceSound((M2C_FIELD(((void *) self), u16 *, 0x864) * 0x2C) + (((s32) gState) + 0x21E4), 2);
            self->voiceHandle  = Sound_Play();
            self->voicePending = 0U;
        }
        temp_r1_2 = self->scrollTop;
        if (((s32) (temp_r1_2 - lineCount) <= 0) && ((s32) (lineCount - temp_r1_2) < 4)) {
            if (self->cursor == lineCount) {
                Text_SetFont(6, 0, -1);
            } else {
                Text_SetFont(5, 0, -1);
            }
            sprintf(text, &data_02131a0c, Text_GetString(0x816));
            *textY = Text_DrawLine(*textY, 0x80, ((lineCount - self->scrollTop) * 0x14) + 0x2E, text, 1);
        }
        self->showUpArrow   = 0;
        self->showDownArrow = 0;
        if ((s32) self->cursor < (s32) lineCount) {
            self->showDownArrow = 1;
        }
        if ((s32) self->cursor > 0) {
            self->showUpArrow = 1;
        }
    }
    if (self->downPressed != 0) {
        self->cursor = (s8) (self->cursor + 1);
        if ((s32) self->cursor >= (s32) (data_0213df44 + 1)) {
            self->cursor = (s8) data_0213df44;
        }
        if ((s32) self->cursor > (s32) (self->scrollTop + 3)) {
            self->scrollTop++;
        }
    } else if (self->upPressed != 0) {
        self->cursor = (s8) (self->cursor - 1);
        temp_r1_3    = self->cursor;
        if (((s32) temp_r1_3 >= (s32) (data_0213df44 + 1)) || ((s32) temp_r1_3 < 0)) {
            self->cursor = 0;
        }
        if ((s32) self->cursor < (s32) self->scrollTop) {
            self->scrollTop--;
        }
    }
    if (self->okPressed == 0) {
        return;
    }
    if (self->cursor != data_0213df44) {
        return;
    }
    self->page          = 7;
    self->listCount     = 0;
    self->selectedSlot  = 0;
    self->unk_86E       = 0;
    self->selectedNpcId = 0x3F;
}
