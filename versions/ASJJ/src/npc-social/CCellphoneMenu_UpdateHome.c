/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 pad0[0x1e];
    u8 used;
    u8 pad1f[0x24 - 0x1f];
} Entry;

typedef struct {
    u8 pad0[8];
    Entry entries[10];
} Board;

typedef struct {
    u8 pad0[0x26];
    u8 up;
    u8 down;
    u8 pad28[0x88 - 0x28];
    u8 state;
    s8 cursor;
    s8 top;
    u8 f8b;
    s8 count;
    u8 pad8d;
    u8 keyDown;
    u8 keyUp;
    u8 keyOk;
    u8 pad91[0x861 - 0x91];
    u8 redraw;
} Page;

extern s32 gCellphoneHomeChoices[];
extern GameState *gState;

void Text_SetFont(s32, s32, s32);
void Text_SetNumberParam(s32, s32);
void Text_SetStringParam(u8 *, s32);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
u8 *Text_GetString(s32);

static inline u8 CountUsed(Board *b) {
    u8 n = 0;
    u8 i;

    for (i = 0; i < 10; i++) {
        if (b->entries[i].used != 0) {
            n++;
        }
    }
    return n;
}

/* Page 0: phone home with 4 choices (table gCellphoneHomeChoices): messages and their count, phonebook, ringtones,
 * close. */
void CCellphoneMenu_UpdateHome(Page *self, s32 *y) {
    u8 i;
    u8 n;

    if (self->redraw != 0) {
        for (i = self->top; i < self->top + 4; i++) {
            if (self->top >= 4) {
                break;
            }
            if (i == self->cursor) {
                Text_SetFont(6, 0, -1);
            } else {
                Text_SetFont(5, 0, -1);
            }
            if (i != 0) {
                *y = Text_DrawLine(*y, 0x80, (i - self->top) * 0x14 + 0x2e, Text_GetString(gCellphoneHomeChoices[i]), 1);
            } else {
                if (CountUsed((Board *) &gState->unk_3038) < 10) {
                    Text_SetNumberParam(CountUsed((Board *) &gState->unk_3038), 0);
                } else {
                    Text_SetStringParam(Text_GetString(0x813), 0);
                }
                *y = Text_DrawLine(*y, 0x80, (i - self->top) * 0x14 + 0x2e, Text_GetString(gCellphoneHomeChoices[i]), 1);
            }
        }
        if (self->cursor == 0) {
            self->up   = 0;
            self->down = 1;
        } else if (self->cursor < 3) {
            self->up   = 1;
            self->down = 1;
        } else {
            self->up   = 1;
            self->down = 0;
        }
    }
    n = CountUsed((Board *) &gState->unk_3038);
    if (n != self->count) {
        self->count  = n;
        self->redraw = 1;
    }
    if (self->keyDown != 0) {
        self->cursor++;
        if (self->cursor >= 4) {
            self->cursor = 3;
        }
        if (self->cursor > self->top + 3) {
            self->top++;
        }
        return;
    }
    if (self->keyUp != 0) {
        self->cursor--;
        if (self->cursor >= 4 || self->cursor < 0) {
            self->cursor = 0;
        }
        if (self->cursor < self->top) {
            self->top--;
        }
        return;
    }
    if (self->keyOk == 0) {
        return;
    }
    switch (self->cursor) {
        case 0:
            self->state = 2;
            break;
        case 1:
            self->state = 5;
            break;
        case 2:
            self->state = 4;
            break;
        case 3:
            self->state = 10;
            break;
    }
}
