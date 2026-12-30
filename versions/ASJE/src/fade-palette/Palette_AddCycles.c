/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Rec {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Rec;

typedef struct List {
    u16 n;
    Rec r[1];
} List;

typedef struct Ent {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
} Ent;

extern s32 gScreen;
extern Ent data_021396f0[][12];
extern s32 data_021396b8[];
extern u32 data_021396c8[];

/* Adds the color rotations of list list: first color, count, delay and flags for each one. */
void Palette_AddCycles(List *list) {
    s32 i;
    for (i = 0; i < list->n; i++) {
        Rec *cycle = &list->r[i];
        s32 d      = cycle->d;
        s32 c      = cycle->c;
        s32 b      = cycle->b;
        s32 a      = cycle->a;
        Ent *slot  = &data_021396f0[gScreen][data_021396b8[gScreen]++];
        slot->f0   = d;
        slot->f1   = c;
        slot->f2   = 0;
        slot->f3   = (u8) a;
        slot->f4   = (u8) a;
        slot->f5   = a + b - 1;
        slot->f6   = (u8) b;
        slot->f7   = (u8) b;
        data_021396c8[gScreen] |= 1 << i;
    }
}
