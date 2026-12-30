/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 f0;
    s32 s[4];
    u8 c[4];
    s32 f18;
    u16 f1c;
    u8 flag;
    u8 f1f;
    s32 f20;
} Elem;

typedef struct {
    u8 pad[8];
    Elem e[10];
} List;

typedef struct {
    u8 pad0[0x53];
    u8 name[0x3030 - 0x53];
    List list;
} Game;

typedef struct {
    u8 pad0[0x26];
    u8 up;
    u8 down;
    u8 pad28[0x56 - 0x28];
    s8 cur;
    s8 last;
    u8 pad58[0x88 - 0x58];
    u8 state;
    s8 cursor;
    s8 top;
    u8 f8b;
    u8 pad8c[2];
    u8 keyDown;
    u8 keyUp;
    u8 keyOk;
    u8 pad91[0x861 - 0x91];
    u8 redraw;
} Page;

extern Game *gState;
extern u8 data_0213e2e8;
extern char data_02131ddc[];

void Sound_Play(s32);
void Text_SetFont(s32, s32, s32);
u8 *Text_GetString(s32);
int sprintf(u8 *, const char *, ...);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
void Text_SetStringParam(u8 *, s32);
void Text_SetNumberParam(s32, s32);
s32 Text_ExpandParams(u8 *, u8 *);
u8 *Text_FindLineBreak(u8 *, s32);
s32 Text_DrawNextLine(s32, s32, s32, s32, u8 **, s32, s32 *);
void Time_FormatClock(void *, u8 *, s32);
void Phone_DeleteMessage(List *, u8);

static inline void Header(Page *o, s32 *y, u8 *buf) {
    u8 *d;
    s32 t;

    if (o->redraw != 0) {
        Text_SetFont(5, 0, -1);
        Time_FormatClock((u8 *) gState + 0x47f0, buf, 0x1e);
        *y = Text_DrawLine(*y, 0xb2, 0x16, buf, 1);
        d  = (u8 *) gState + 0x47f0;
        t  = *(s32 *) (d + 4);
        Text_SetNumberParam(*(s32 *) (d + 8), 0);
        Text_SetNumberParam(t, 1);
        *y = Text_DrawLine(*y, 0x70, 0x16, Text_GetString(0x83c), 1);
    }
    if ((u8) * (s32 *) ((u8 *) gState + 0x4804) != o->f8b) {
        o->f8b    = *(s32 *) ((u8 *) gState + 0x4804);
        o->redraw = 1;
    }
}

static inline u8 CountUsed(List *b) {
    u8 n = 0;
    u8 i;

    for (i = 0; i < 10; i++) {
        if (b->e[i].flag != 0) {
            n++;
        }
    }
    return n;
}

/* Page 3: shows a message, marks it read and plays its voice; then next choice (0x81A), delete (0x819) or back to
 * the list. */
void CCellphoneMenu_UpdateMessageView(Page *self, s32 *y, u8 *buf) {
    s32 charLimit;
    u8 *scan;
    u8 *lineStart;
    u8 lineCount;
    u8 i;
    Elem *e;

    if (self->redraw != 0) {
        gState->list.e[(u8) self->cur].f1f = 1;
        if (self->last != self->cur) {
            Sound_Play(gState->list.e[(u8) self->cur].f20);
            self->last = self->cur;
        }
        Text_SetFont(5, 0, -1);
        if (0 - self->top >= 0 && 0 - self->top <= 3) {
            if (self->cursor == 0) {
                Text_SetFont(6, 0, -1);
            } else {
                Text_SetFont(5, 0, -1);
            }
            sprintf(buf, data_02131ddc, Text_GetString(gState->list.e[(u8) self->cur].f1c + 0x143));
            *y = Text_DrawLine(*y, 0x80, (0 - self->top) * 0x14 + 0x2e, buf, 1);
        }
        charLimit = 0x7fffffff;
        e         = &gState->list.e[(u8) self->cur];
        for (i = 0; i < 4; i++) {
            if (i == 0 && e->s[i] == 0) {
                Text_SetStringParam(gState->name, 0);
            } else if (e->c[i] != 0 || e->s[i] == 0) {
                Text_SetNumberParam(e->s[i], i);
            } else {
                Text_SetStringParam(Text_GetString(e->s[i]), i);
            }
        }
        Text_ExpandParams(Text_GetString(gState->list.e[(u8) self->cur].f18), buf);
        scan      = buf;
        lineCount = 1;
        while (scan != 0 && *scan != 0) {
            scan = Text_FindLineBreak(scan, 0xaa);
            lineCount++;
        }
        lineStart = buf;
        lineCount = 1;
        while (lineStart != 0 && *lineStart != 0) {
            if (self->top - lineCount <= 0 && lineCount - self->top < 4) {
                u8 *cursorPtr;
                if (self->cursor == lineCount) {
                    Text_SetFont(6, 0, -1);
                } else {
                    Text_SetFont(5, 0, -1);
                }
                cursorPtr = lineStart;
                *y = Text_DrawNextLine(*y, 0x80, (lineCount - self->top) * 0x14 + 0x2e, 0xaa, &cursorPtr, 1, &charLimit);
                lineStart = cursorPtr;
            } else {
                lineStart = Text_FindLineBreak(lineStart, 0xaa);
            }
            lineCount++;
        }
        data_0213e2e8 = lineCount;
        if (self->cursor == lineCount) {
            Text_SetFont(6, 0, -1);
        } else {
            Text_SetFont(5, 0, -1);
        }
        if (lineCount - self->top >= 0 && lineCount - self->top <= 3) {
            sprintf(buf, data_02131ddc, Text_GetString(0x81a));
            *y = Text_DrawLine(*y, 0x80, (lineCount - self->top) * 0x14 + 0x2e, buf, 1);
        }
        if (self->cursor == lineCount + 1) {
            Text_SetFont(6, 0, -1);
        } else {
            Text_SetFont(5, 0, -1);
        }
        if (lineCount + 1 - self->top >= 0 && lineCount + 1 - self->top <= 3) {
            sprintf(buf, data_02131ddc, Text_GetString(0x819));
            *y = Text_DrawLine(*y, 0x80, (lineCount + 1 - self->top) * 0x14 + 0x2e, buf, 1);
        }
        if (self->cursor == lineCount + 2) {
            Text_SetFont(6, 0, -1);
        } else {
            Text_SetFont(5, 0, -1);
        }
        if (lineCount + 2 - self->top >= 0 && lineCount + 2 - self->top <= 3) {
            sprintf(buf, data_02131ddc, Text_GetString(0x816));
            *y = Text_DrawLine(*y, 0x80, (lineCount + 2 - self->top) * 0x14 + 0x2e, buf, 1);
        }
        if (self->cursor == 0) {
            self->down = 1;
            self->up   = 0;
        } else if (self->cursor < lineCount + 2) {
            self->down = 1;
            self->up   = 1;
        } else {
            self->down = 0;
            self->up   = 1;
        }
    }
    if (self->redraw != 0) {
        Header(self, y, buf);
    }
    if (self->keyDown != 0) {
        self->cursor++;
        if (self->cursor >= data_0213e2e8 + 3) {
            self->cursor = data_0213e2e8 + 2;
        }
        if (self->cursor > self->top + 1) {
            self->top++;
        }
        return;
    }
    if (self->keyUp != 0) {
        self->cursor--;
        if (self->cursor >= data_0213e2e8 + 3 || self->cursor < 0) {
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
    if (self->cursor == data_0213e2e8) {
        self->cursor = 0;
        self->top    = 0;
        if (CountUsed(&gState->list) != 0) {
            self->cur++;
            while (gState->list.e[(u8) self->cur].flag == 0) {
                self->cur++;
                if (self->cur >= 10) {
                    self->cur = 0;
                }
            }
            return;
        }
        self->state = 2;
        return;
    }
    if (self->cursor == data_0213e2e8 + 1) {
        self->last = -1;
        Phone_DeleteMessage(&gState->list, self->cur);
        self->cur = 0;
        e         = &gState->list.e[(u8) self->cur];
        if (e->flag == 0 || e->f18 == 0) {
            self->state = 2;
        }
        self->cursor = 0;
        self->top    = 0;
        return;
    }
    if (self->cursor == data_0213e2e8 + 2) {
        self->last  = -1;
        self->state = 2;
    }
}
