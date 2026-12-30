/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Cell {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Cell;

typedef struct Row {
    Cell cell[14];
    s32 v[7];
    s32 n;
} Row;

typedef struct Obj {
    Row rows[6];
    s32 f210[2];
    s32 f218[2];
    s32 f220[33];
    u8 f2a4[33];
    u8 f2c5;
    u8 f2c6;
    u8 f2c7;
    s32 f2c8;
    s32 f2cc;
    s32 f2d0;
    s32 f2d4;
    u8 f2d8;
    u8 f2d9;
    u8 pad2da[2];
    s32 f2dc;
    s32 f2e0;
    u8 pad2e4[0x31C - 0x2E4];
    u16 f31c[13];
    u8 f336;
    u8 f337;
} Obj;

extern const Cell data_0211f4fc;
extern const Cell gNewGameFurniture[6][6];

static inline void SetCell(Cell *dst, const Cell *src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}

/* Prepares the hotel of a new game: 6 guest rooms with 6 pieces of furniture from gNewGameFurniture, the objects
 * of the month and all counters empty. */
void Hotel_InitNewGame(Obj *hotel) {
    s32 cell;
    s32 k;
    s32 row;
    s32 i;
    s32 set;
    s32 m;

    for (row = 0; row < 6; row++) {
        Row *room = &hotel->rows[row];

        for (i = 0; i < 14; i++) {
            SetCell(&room->cell[i], &data_0211f4fc);
        }
        for (k = 0; k < 7; k++) {
            room->v[k] = 0;
        }
        room->n = 0;
    }
    hotel->f31c[0]  = 0xE2;
    hotel->f31c[1]  = 0xB9;
    hotel->f31c[2]  = 0xE0;
    hotel->f31c[3]  = 0xEE;
    hotel->f31c[4]  = 0xE7;
    hotel->f31c[5]  = 0xEF;
    hotel->f31c[6]  = 0xE8;
    hotel->f31c[7]  = 0xED;
    hotel->f31c[8]  = 0xE5;
    hotel->f31c[9]  = 0x9B;
    hotel->f31c[10] = 0xE6;
    hotel->f31c[11] = 0xA1;
    hotel->f31c[12] = 0x1A1;
    {
        Row *room           = hotel->rows;
        const Cell(*src)[6] = gNewGameFurniture;

        for (set = 0; set < 6; set++, room++, src++) {
            for (cell = 0; cell < 6; cell++) {
                SetCell(&room->cell[cell], &(*src)[cell]);
            }
            for (k = 1; k < 7; k++) {
                room->v[k] = 1;
            }
            room->v[0] = 0;
            room->n    = 6;
        }
    }
    for (m = 0; m < 2; m++) {
        hotel->f210[m] = 0;
    }
    for (row = 0; row < 2; row++) {
        hotel->f218[row] = 0;
    }
    for (i = 0; i < 33; i++) {
        hotel->f220[i] = 0x80000000;
        hotel->f2a4[i] = 0x2A;
    }
    hotel->f2e0 = -1;
    hotel->f2c5 = 0;
    hotel->f2c6 = 0xFF;
    hotel->f2c7 = 0xFF;
    hotel->f2c8 = 0;
    hotel->f2cc = 0x80000000;
    hotel->f2d0 = 0;
    hotel->f2d4 = 0x80000000;
    hotel->f2dc = 0x80000000;
    hotel->f336 = 0x21;
    hotel->f337 = 0x58;
    hotel->f2d8 = 0xD;
    hotel->f2d9 = 0;
}
