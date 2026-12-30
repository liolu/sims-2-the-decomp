/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02083EFCItem {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} Func02083EFCItem; /* size 0x10 */

typedef struct Func02083EFCEntry {
    /* 0x00 */ Func02083EFCItem items[15];
    /* 0xF0 */ s32 unk_F0;
    /* 0xF4 */ s32 unk_F4;
    /* 0xF8 */ s8 unk_F8;
    /* 0xF9 */ u8 unk_F9[3];
} Func02083EFCEntry; /* size 0xFC */

typedef struct Func02083EFCObj {
    /* 0x0000 */ u8 unk_00[8];
    /* 0x0008 */ s32 unk_08;
    /* 0x000C */ u8 unk_0C[0x18];
    /* 0x0024 */ s32 unk_24;
    /* 0x0028 */ s32 unk_28;
    /* 0x002C */ s32 unk_2C;
    /* 0x0030 */ s32 unk_30;
    /* 0x0034 */ s32 unk_34;
    /* 0x0038 */ u8 unk_38[3];
    /* 0x003B */ s8 unk_3B[0x1D];
    /* 0x0058 */ s32 unk_58;
    /* 0x005C */ u8 unk_5C[0x1C];
    /* 0x0078 */ Func02083EFCEntry entries[33];
    /* 0x20F4 */ u8 unk_20F4[0x44];
    /* 0x2138 */ s32 unk_2138;
    /* 0x213C */ s32 unk_213C;
    /* 0x2140 */ s32 unk_2140;
    /* 0x2144 */ u8 unk_2144[0xC];
    /* 0x2150 */ s32 unk_2150;
} Func02083EFCObj;

M2C_UNK Player_Reset(void *);

/* Constructor of the player data (State+0x18): empties the ground objects of the 33 rooms, sets the name "Sim" and
 * zeroes everything else. */
void *Player_Ctor(void *player) {
    Func02083EFCObj *self = player;
    Func02083EFCEntry *roomPickups;
    Func02083EFCItem *pickup;

    self->unk_08 = 0;
    self->unk_24 = 0x80000000;
    self->unk_28 = 0x80000000;
    self->unk_2C = 0;
    self->unk_30 = 0;
    self->unk_34 = 0;
    roomPickups  = self->entries;
    do {
        pickup = roomPickups->items;
        do {
            pickup->unk_00 = 0;
            pickup->unk_04 = 0;
            pickup->unk_08 = 0;
            pickup++;
        } while (pickup != &roomPickups->items[15]);
        roomPickups->unk_F4 = 0x80000000;
        roomPickups->unk_F8 = 0;
        roomPickups++;
    } while (roomPickups != &self->entries[33]);
    self->unk_2138  = 0;
    self->unk_213C  = 0;
    self->unk_2140  = 0;
    self->unk_2150  = 0x80000000;
    self->unk_3B[0] = -0x10;  // default name: two characters of two bytes (F0 8F, F0 B6)
    self->unk_3B[1] = -0x71;
    self->unk_3B[2] = -0x10;
    self->unk_3B[3] = -0x4A;
    self->unk_3B[4] = 0;
    Player_Reset(self);
    self->unk_58 = 0;
    return self;
}
