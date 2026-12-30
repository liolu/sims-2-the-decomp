/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 pad0[0x1c];
    u16 id;
    u8 used;
    u8 named;
    u8 pad20[0x24 - 0x20];
} Entry;

typedef struct {
    u8 pad0[8];
    Entry entries[10];
} Board;

typedef struct {
    u8 pad0[0x26];
    u8 up;
    u8 down;
    u8 pad28[0x56 - 0x28];
    s8 picked;
    u8 pad57[0x88 - 0x57];
    u8 state;
    s8 cursor;
    s8 top;
    u8 f8b;
    s8 f8c;
    s8 count;
    u8 keyDown;
    u8 keyUp;
    u8 keyOk;
    u8 pad91[0x861 - 0x91];
    u8 redraw;
} Page;

extern u8 *gState;
extern u8 data_02131a0c[];

void Text_SetFont(s32, s32, s32);
void Time_FormatClock(void *, u8 *, s32);
void Text_SetNumberParam(s32, s32);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
u8 *Text_GetString(s32);
u8 *strcpy(u8 *, u8 *);
s32 strlen(u8 *);
int sprintf(u8 *, u8 *, ...);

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

static inline void Header(Page *o, s32 *y, u8 *buf) {
    u8 *d;
    s32 t;

    if (o->redraw != 0) {
        Text_SetFont(5, 0, -1);
        Time_FormatClock(gState + 0x47f8, buf, 0x1e);
        *y = Text_DrawLine(*y, 0xb2, 0x16, buf, 1);
        d  = gState + 0x47f8;
        t  = *(s32 *) (d + 4);
        Text_SetNumberParam(*(s32 *) (d + 8), 0);
        Text_SetNumberParam(t, 1);
        *y = Text_DrawLine(*y, 0x70, 0x16, Text_GetString(0x83c), 1);
    }
    if ((u8) * (s32 *) (gState + 0x480c) != o->f8b) {
        o->f8b    = *(s32 *) (gState + 0x480c);
        o->redraw = 1;
    }
}

/* Page 2: lists the kept messages (10 at most, State+0x3040, 0x24 bytes each) with a mark on unread ones (+0x1F
 * zero); confirm opens the reading page. */
void CCellphoneMenu_UpdateMessageList(Page *self, s32 *y, u8 *buf) {
    u8 i;
    s32 textLength;
    Board *board;

    if (self->redraw != 0) {
        for (i = self->top; i < self->top + 4; i++) {
            board = (Board *) &((GameState *) gState)->unk_3038;
            if (self->top >= CountUsed(board) + 1) {
                break;
            }
            if (i == self->cursor) {
                Text_SetFont(6, 0, -1);
            } else {
                Text_SetFont(5, 0, -1);
            }
            board = (Board *) &((GameState *) gState)->unk_3038;
            if (i < CountUsed(board)) {
                buf[0] = 0;
                if (((Board *) &((GameState *) gState)->unk_3038)->entries[i].named == 0) {
                    strcpy(buf, Text_GetString(0xa1b));
                }
                textLength = strlen(buf);
                strcpy(buf + textLength, Text_GetString(((Board *) &((GameState *) gState)->unk_3038)->entries[i].id + 0x143));
                *y = Text_DrawLine(*y, 0x80, (i - self->top) * 0x14 + 0x2e, buf, 1);
            } else if (i == CountUsed(board)) {
                sprintf(buf, data_02131a0c, Text_GetString(0x816));
                *y = Text_DrawLine(*y, 0x80, (i - self->top) * 0x14 + 0x2e, buf, 1);
            }
        }
        board = (Board *) &((GameState *) gState)->unk_3038;
        if (CountUsed(board) != 0) {
            if (self->cursor == 0) {
                self->down = 1;
                self->up   = 0;
            } else if (self->cursor < CountUsed(board) - 1) {
                self->down = 1;
                self->up   = 1;
            } else {
                self->down = 0;
                self->up   = 1;
            }
        } else {
            self->down = 0;
            self->up   = 0;
        }
    }
    if (self->redraw != 0) {
        Header(self, y, buf);
    }
    if (self->keyDown != 0) {
        self->cursor++;
        board = (Board *) &((GameState *) gState)->unk_3038;
        if (self->cursor >= CountUsed(board) + 1) {
            self->cursor = CountUsed(board);
        }
        if (self->cursor > self->top + 3) {
            self->top++;
        }
    } else if (self->keyUp != 0) {
        self->cursor--;
        if (self->cursor >= CountUsed((Board *) &((GameState *) gState)->unk_3038) + 1 || self->cursor < 0) {
            self->cursor = 0;
        }
        if (self->cursor < self->top) {
            self->top--;
        }
    } else if (self->keyOk != 0) {
        if (self->cursor < CountUsed((Board *) &((GameState *) gState)->unk_3038)) {
            self->state  = 3;
            self->picked = self->cursor;
        } else {
            self->state = 0;
        }
    }
    board = (Board *) &((GameState *) gState)->unk_3038;
    if (self->count != CountUsed(board)) {
        self->count  = CountUsed(board);
        self->redraw = 1;
    }
}
