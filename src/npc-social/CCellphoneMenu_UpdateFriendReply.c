/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Text_SetStringParam();
s32 Text_DrawLine();
s32 Text_DrawNextLine();
u8 *Text_FindLineBreak();
void Text_ExpandParams();
void Text_SetFont();
s32 Text_GetString();
void Npc_GetVoiceSound();
s32 Sound_IsPlaying();
s32 Sound_Play();
void sprintf();
void strcpy();
extern u8 data_02131f1c;
extern u8 data_0213e42c;
extern GameState *gState;

/* Page 9: the called NPC tells their mood (text 0x826 + mood) and room (text 0x43 + room) with text 0x824, or
 * 0x825 if they are not in town. */
void CCellphoneMenu_UpdateFriendReply(CCellphoneMenu *self, s32 *textY, u8 *textBuf) {
    u8 buf1[32];
    u8 buf2[32];
    s32 charLimit;
    u8 *cursor;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    u8 *text;
    u8 *scan;
    u32 mood;
    u8 *npcRecord;
    s8 t;
    s8 t1;
    s8 t2;
    s32 textId;
    u8 *lineStart;
    u8 lineCount;

    text = textBuf;
    if (self->redraw != 0) {
        t = self->scrollTop;
        if (t <= 0 && t < 4) {
            if (self->cursor == 0) {
                Text_SetFont(6, 0, -1);
            } else {
                Text_SetFont(5, 0, -1);
            }
            strcpy(text, Text_GetString(self->contactNpcId + 0x143));
            *textY = Text_DrawLine(*textY, 0x80, (0 - self->scrollTop) * 0x14 + 0x2e, text, 1);
        }
        charLimit = 0x7fffffff;
        npcRecord = (u8 *) gState + 0x21dc + self->contactNpcId * 0x2c;
        mood      = npcRecord[0x1a];
        if (mood > 4) {
            mood = 0;
        }
        textId = *(s32 *) (npcRecord + 4) + 0x43;
        strcpy(buf1, Text_GetString(mood + 0x826));
        strcpy(buf2, Text_GetString(textId));
        Text_SetStringParam(buf1, 0);
        Text_SetStringParam(buf2, 1);
        textId    = 0x824;
        npcRecord = (u8 *) gState + 0x21dc + self->contactNpcId * 0x2c;
        if (*(s32 *) (npcRecord + 0x10) == 0 || *(s32 *) (npcRecord + 4) == 0x21) {
            Text_SetStringParam(gState->playerName, 0);
            textId = 0x825;
        }
        Text_ExpandParams(Text_GetString(textId), text);
        scan = text;
        while (scan != 0 && *scan != 0) {
            scan = Text_FindLineBreak(scan, 0xaa);
        }
        lineStart = text;
        lineCount = 1;
        if (*text != 0) {
            sp10 = 5;
            sp14 = 1;
            sp18 = 0x80;
            do {
                t1 = self->scrollTop;
                if (t1 - lineCount <= 0 && lineCount - t1 < 4) {
                    if (self->cursor == lineCount) {
                        Text_SetFont(6, 0, -1);
                    } else {
                        Text_SetFont(sp10, 0, -1);
                    }
                    cursor = lineStart;
                    *textY = Text_DrawNextLine(*textY, sp18, (lineCount - self->scrollTop) * 0x14 + 0x2e, 0xaa, &cursor, sp14,
                                               &charLimit);
                    lineStart = cursor;
                } else {
                    lineStart = Text_FindLineBreak(lineStart, 0xaa);
                }
                lineCount += 1;
            } while (*lineStart != 0);
        }
        data_0213e42c = lineCount;
        if (self->voicePending != 0 && Sound_IsPlaying(self->voiceHandle) == 0) {
            Npc_GetVoiceSound((u8 *) gState + 0x21dc + self->contactNpcId * 0x2c, 2);
            self->voiceHandle  = Sound_Play();
            self->voicePending = 0;
        }
        t2 = self->scrollTop;
        if (t2 - lineCount <= 0 && lineCount - t2 < 4) {
            if (self->cursor == lineCount) {
                Text_SetFont(6, 0, -1);
            } else {
                Text_SetFont(5, 0, -1);
            }
            sprintf(text, &data_02131f1c, Text_GetString(0x816));
            *textY = Text_DrawLine(*textY, 0x80, (lineCount - self->scrollTop) * 0x14 + 0x2e, text, 1);
        }
        self->showUpArrow   = 0;
        self->showDownArrow = 0;
        if (self->cursor < lineCount) {
            self->showDownArrow = 1;
        }
        if (self->cursor > 0) {
            self->showUpArrow = 1;
        }
    }
    if (self->downPressed != 0) {
        self->cursor = self->cursor + 1;
        if (self->cursor >= data_0213e42c + 1) {
            self->cursor = data_0213e42c;
        }
        if ((s32) * (s8 *) &self->cursor > (s32) (self->scrollTop + 3)) {
            (self->scrollTop)++;
        }
    } else if (self->upPressed != 0) {
        self->cursor = self->cursor - 1;
        t            = self->cursor;
        if (t >= data_0213e42c + 1 || t < 0) {
            self->cursor = 0;
        }
        if ((s32) * (s8 *) &self->cursor < (s32) * (s8 *) &self->scrollTop) {
            (self->scrollTop)--;
        }
    }
    if (self->okPressed == 0) {
        return;
    }
    if (self->cursor != data_0213e42c) {
        return;
    }
    self->page          = 7;
    self->listCount     = 0;
    self->selectedSlot  = 0;
    self->unk_86E       = 0;
    self->selectedNpcId = 0x3f;
}
