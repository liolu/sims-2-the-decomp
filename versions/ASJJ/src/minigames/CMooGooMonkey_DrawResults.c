/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} S16;

typedef struct {
    s32 id;
    u8 pad4[6];
    u8 f15a;
    u8 f15b;
    u8 f15c;
    u8 padd[0x1b];
} Ent;

typedef struct {
    u8 pad0[0x150];
    Ent ent[3];
    s32 f1c8;
    s32 f1cc;
    s32 f1d0;
    s32 f1d4;
    s32 f1d8;
    s32 f1dc;
    s32 f1e0;
    u8 pad1e4[6];
    u8 f1ea;
    u8 pad1eb[0xc];
    char names[3][0x10];
} Obj;

void Text_SetSecondNumber(u8);
void Text_SetThirdString(char *);
void Text_SetFirstString(char *);
s32 Text_DrawWrappedAdvance(s32, s32, s32 *, s32, char *, s32);
void Text_SetLineHeight(s32);
void Text_SetFont(s32, s32, s32);
void Text_SetLayer(S16);
char *Text_GetString(s32);
void Menu_CenterWindow(s32 *, s32 *, s32, s32);
void Menu_FitWindowToText(s32 *, s32 *, s32 *, char *, s32, s32);
void Menu_DrawWindowFrame(s32, s32, s32, s32);
extern GameState *gState;
extern S16 data_ov010_02152634;
extern u8 data_ov010_02152a00;

/* Shows the final ranking: for each player, sorted by rank (+0x15C), their name, score and fruit (texts 0x6D9 to
 * 0x6DB). */
void CMooGooMonkey_DrawResults(Obj *self) {
    s32 n;
    s32 i;
    u8 rankOrder[3];
    s32 lineCount;
    s32 textCursor;
    char *s;
    u8 playerIndex;

    n          = 0;
    lineCount  = 0;
    textCursor = 0x3e;
    for (i = 0; i < 3; i++) {
        rankOrder[i] = 3;
    }
    for (i = 0; i < 3; i++) {
        if (self->ent[i].f15c == 0) {
            rankOrder[n++] = i;
        }
    }
    for (i = 0; i < 3; i++) {
        if (self->ent[i].f15c == 1) {
            rankOrder[n++] = i;
        }
    }
    for (i = 0; i < 3; i++) {
        if (self->ent[i].f15c == 2) {
            rankOrder[n++] = i;
        }
    }
    Text_SetLayer(data_ov010_02152634);
    Text_SetFont(3, 0, -1);
    Text_SetLineHeight(0xC);
    self->f1d0 = 0;
    self->f1d4 = 0;
    for (i = 0; i < 3; i++) {
        playerIndex = rankOrder[i];
        if (!(self->ent[playerIndex].f15b & 1)) {
            if (self->f1ea & 1) {
                s = Text_GetString(self->ent[playerIndex].id);
            } else if (data_ov010_02152a00 != 0) {
                s = self->names[playerIndex];
            } else {
                s = ((char *) gState) + 0x53;
            }
        } else {
            s = Text_GetString(self->ent[playerIndex].id);
        }
        Text_SetFirstString(s);
        Text_SetSecondNumber(self->ent[rankOrder[i]].f15a);
        Text_SetThirdString(Text_GetString(rankOrder[i] + 0x6d6));
        Menu_FitWindowToText(&self->f1d0, &self->f1d4, &lineCount, Text_GetString(self->ent[rankOrder[i]].f15c + 0x6d9), 0, 0);
        Menu_CenterWindow(&self->f1c8, &self->f1cc, self->f1d0, self->f1d4);
        self->f1d8 = self->f1c8 * 8 + self->f1d0 * 8 / 2;
        self->f1dc = (self->f1d0 - 2) * 8;
        self->f1e0 = (self->f1cc + 1) * 8 + 3;
    }
    Menu_DrawWindowFrame(self->f1c8, self->f1cc, self->f1d0, self->f1d4);
    for (i = 0; i < 3; i++) {
        playerIndex = rankOrder[i];
        if (!(self->ent[playerIndex].f15b & 1)) {
            if (self->f1ea & 1) {
                s = Text_GetString(self->ent[playerIndex].id);
            } else if (data_ov010_02152a00 != 0) {
                s = self->names[playerIndex];
            } else {
                s = ((char *) gState) + 0x53;
            }
        } else {
            s = Text_GetString(self->ent[playerIndex].id);
        }
        Text_SetFirstString(s);
        Text_SetSecondNumber(self->ent[rankOrder[i]].f15a);
        Text_SetThirdString(Text_GetString(rankOrder[i] + 0x6d6));
        textCursor = Text_DrawWrappedAdvance(textCursor, self->f1d8, &self->f1e0, self->f1dc,
                                             Text_GetString(self->ent[rankOrder[i]].f15c + 0x6d9), 1);
    }
}
