/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 gScreen;

typedef struct {
    u8 pad0[0x10];
    s32 mode;
    u8 pad14[0x34 - 0x14];
    u8 text[0x434 - 0x34];
    u8 text2[0x538 - 0x434];
    s32 flag;
    s32 x;
    s32 count;
    s32 h;
    s32 y;
    u8 pad54c[0x550 - 0x54c];
    s32 w;
    s32 sel;
    u16 tiles[32][32];
    u8 pad[0xd98 - 0x558 - 0x800];
    s32 screen;
    u32 tile;
    s32 pal;
} O;

void Bg_FillLayerWithColor(s32 layer, s32 tile, s32 col);
s32 Text_DrawLine(s32 a, s32 b, s32 c, u8 *p, s32 d);
s32 Text_DrawWrapped(s32 a, s32 b, s32 c, s32 d, u8 *p, s32 e);
s32 Text_CountLines(u8 *p, s32 w);
void CPopupManager_DrawButtons(O *o, u16 *t, s32 k);

static inline void CopyRow(O *o, s32 i) {
    u16 *src = (u16 *) (gScreen * 0x200000 + 0x6000000 + o->screen * 0x800) + (i * 32 + 1);
    s32 j;
    for (j = 1; j < ((o->w - 16) >> 3) + 1; j++) {
        o->tiles[i][j] = *src++;
    }
    o->tiles[i][0]                              = (o->tile + 4) | (o->pal << 12);
    o->tiles[i][(u32) (((o->w - 16) >> 3) + 1)] = (o->tile + 6) | (o->pal << 12);
}

/* Builds a message window: writes the title and the word-wrapped text, then the frame, separator and buttons into
 * the map at +0x558, vertically centered. */
void CPopupManager_BuildWindow(O *self) {
    s32 row;
    s32 lineCount;
    s32 i;
    s32 j;
    u16 *src;

    Bg_FillLayerWithColor(0, (u16) (self->tile + 5), (u16) (self->pal * 16 + 12));
    self->x     = (u16) (self->tile + 0x37);
    self->count = 1;
    if (self->flag != 0) {
        self->x = Text_DrawLine(self->x, self->w >> 1, self->count * 8 + 3, self->text2, 1);
        self->count += 4;
    }
    Text_DrawWrapped(self->x, 8, self->count * 8 + 3, self->w - 16, self->text, 0);
    row       = 1;
    lineCount = Text_CountLines(self->text, self->w - 16);
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 32; j++) {
            self->tiles[i][j] = self->tile | (self->pal << 12);
        }
    }
    for (i = 1; i < ((self->w - 16) >> 3) + 1; i++) {
        self->tiles[0][i] = (self->tile + 2) | (self->pal << 12);
    }
    self->tiles[0][0]                                 = (self->tile + 1) | (self->pal << 12);
    self->tiles[0][(u32) (((self->w - 16) >> 3) + 1)] = (self->tile + 3) | (self->pal << 12);
    if (self->flag != 0) {
        s32 k;
        for (k = 1; k < 3; k++) {
            CopyRow(self, k);
        }
        for (i = 1; i < ((self->w - 16) >> 3) + 1; i++) {
            self->tiles[3][i] = (self->tile + 0xb) | (self->pal << 12);
        }
        self->tiles[3][0]                                 = (self->tile + 0xa) | (self->pal << 12);
        self->tiles[3][(u32) (((self->w - 16) >> 3) + 1)] = (self->tile + 0xc) | (self->pal << 12);
        for (i = 1; i < ((self->w - 16) >> 3) + 1; i++) {
            self->tiles[4][i] = (self->tile + 0x80b) | (self->pal << 12);
        }
        self->tiles[4][0]                                 = (self->tile + 0x80a) | (self->pal << 12);
        self->tiles[4][(u32) (((self->w - 16) >> 3) + 1)] = (self->tile + 0x80c) | (self->pal << 12);
        row += 4;
    }
    {
        s32 m;
        for (m = row; m < row + lineCount * 2; m++) {
            CopyRow(self, m);
        }
    }
    row += lineCount * 2;
    if (self->mode != 3) {
        for (i = 1; i < ((self->w - 16) >> 3) + 1; i++) {
            self->tiles[row][i] = (self->tile + 0xb) | (self->pal << 12);
        }
        self->tiles[row][0]                                 = (self->tile + 0xa) | (self->pal << 12);
        self->tiles[row][(u32) (((self->w - 16) >> 3) + 1)] = (self->tile + 0xc) | (self->pal << 12);
        for (i = row + 1; i < row + 4; i++) {
            for (j = 1; j < ((self->w - 16) >> 3) + 1; j++) {
                self->tiles[i][j] = (self->tile + 0xe) | (self->pal << 12);
            }
            self->tiles[i][0]                                 = (self->tile + 0xd) | (self->pal << 12);
            self->tiles[i][(u32) (((self->w - 16) >> 3) + 1)] = (self->tile + 0xf) | (self->pal << 12);
        }
        self->sel = row + 1;
        CPopupManager_DrawButtons(self, &self->tiles[0][0], 3);
        for (i = 1; i < ((self->w - 16) >> 3) + 1; i++) {
            self->tiles[(u32) (row + 4)][i] = (self->tile + 0x11) | (self->pal << 12);
        }
        self->tiles[(u32) (row + 4)][0]                                 = (self->tile + 0x10) | (self->pal << 12);
        self->tiles[(u32) (row + 4)][(u32) (((self->w - 16) >> 3) + 1)] = (self->tile + 0x12) | (self->pal << 12);
        row += 5;
    } else {
        for (i = 1; i < ((self->w - 16) >> 3) + 1; i++) {
            self->tiles[row][i] = (self->tile + 8) | (self->pal << 12);
        }
        self->tiles[row][0]                                 = (self->tile + 7) | (self->pal << 12);
        self->tiles[row][(u32) (((self->w - 16) >> 3) + 1)] = (self->tile + 9) | (self->pal << 12);
        row += 1;
    }
    self->count = row;
    self->h     = 0x60 - self->count * 4;
}
