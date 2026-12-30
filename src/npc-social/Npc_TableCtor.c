/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Npc_ResetTable(void *);

typedef struct Func020825B0EntA {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    u8 unk_18[2];
    s8 unk_1A;
    s8 unk_1B;
    s8 unk_1C;
    s8 unk_1D;
    u8 unk_1E[2];
    s32 unk_20;
    s32 unk_24;
    s8 unk_28;
} Func020825B0EntA;

typedef struct Func020825B0EntB {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s8 unk_1C;
    s8 unk_1D;
    s8 unk_1E;
    s8 unk_1F;
    s32 unk_20;
    s16 unk_24;
    s8 unk_26;
    s8 unk_27;
    s32 unk_28;
    s32 unk_2C;
    s16 unk_30;
    s16 unk_32;
    s8 unk_34;
    s8 unk_35;
    s8 unk_36;
    s32 unk_38;
    s16 unk_3C;
    u8 unk_3E[6];
    s8 unk_44;
    s32 unk_48;
} Func020825B0EntB;

typedef struct Func020825B0Obj {
    Func020825B0EntA unk_000[57];
    u8 unk_9CC[0x40];
    Func020825B0EntB unk_A0C[10];
} Func020825B0Obj;

/* Constructor of the NPC table (State+0x21DC): empty values for 57 records and 10 quests, then a full reset. */
void *Npc_TableCtor(void *arg0) {
    Func020825B0Obj *npcTable = arg0;
    Func020825B0EntB *quest;
    Func020825B0EntA *record;

    record = npcTable->unk_000;
    do {
        record->unk_00 = 0x80000000;
        record->unk_14 = 0;
        record->unk_20 = 0x80000000;
        record->unk_1A = 0;
        record->unk_1B = 3;
        record->unk_1C = 0;
        record->unk_1D = 0;
        record->unk_14 = 0;
        record->unk_28 = 0;
        record->unk_04 = 0x21;
        record->unk_08 = 0x21;
        record->unk_0C = -1;
        record->unk_10 = 0;
        record->unk_00 = 0x80000000;
        record->unk_24 = 0;
        record->unk_14 = record->unk_14 & ~1;
        record++;
    } while (record != &npcTable->unk_000[57]);
    quest = npcTable->unk_A0C;
    do {
        quest->unk_00 = 0x80000000;
        quest->unk_04 = 0x80000000;
        quest->unk_08 = 0x80000000;
        quest->unk_20 = 0;
        quest->unk_24 = 0;
        quest->unk_26 = 1;
        quest->unk_27 = 0;
        quest->unk_28 = 0x47;
        quest->unk_0C = 0;
        quest->unk_10 = 0;
        quest->unk_14 = 0;
        quest->unk_18 = 0;
        quest->unk_1D = 0;
        quest->unk_1C = 0;
        quest->unk_1E = 0;
        quest->unk_1F = 0;
        quest->unk_44 = 0;
        quest->unk_48 = -1;
        quest->unk_3C = 0;
        quest->unk_2C = 0;
        quest->unk_30 = 0;
        quest->unk_32 = 0;
        quest->unk_34 = 0;
        quest->unk_35 = 1;
        quest->unk_36 = 0;
        quest->unk_38 = 0;
        quest++;
    } while (quest != &npcTable->unk_A0C[10]);
    Npc_ResetTable(npcTable);
    return npcTable;
}
