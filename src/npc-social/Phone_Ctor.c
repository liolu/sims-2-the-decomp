/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func0205E868Entry {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s8 unk_14;
    s8 unk_15;
    s8 unk_16;
    s8 unk_17;
    s32 unk_18;
    s16 unk_1C;
    s8 unk_1E;
    s8 unk_1F;
    s32 unk_20;
} Func0205E868Entry;

typedef struct Func0205E868Obj {
    s8 unk_00;
    u8 unk_01;
    s16 unk_02;
    s8 unk_04;
    s8 unk_05;
    u8 unk_06[2];
    Func0205E868Entry unk_08[10];
    Func0205E868Entry unk_170;
    u8 unk_194;
    s8 unk_195;
} Func0205E868Obj;

/* Empties phone memory: 10 messages of 0x24 bytes at +8, no pending call (+0x170), ringtone 0 (+0x195). */
void Phone_Ctor(void *memory) {
    Func0205E868Obj *phone = memory;
    Func0205E868Entry *slot;
    u8 i;

    slot = phone->unk_08;
    do {
        slot->unk_00 = 0x80000000;
        slot->unk_18 = 0;
        slot->unk_1C = 0;
        slot->unk_1E = 1;
        slot->unk_1F = 0;
        slot->unk_20 = 0x47;
        slot->unk_04 = 0;
        slot->unk_08 = 0;
        slot->unk_0C = 0;
        slot->unk_10 = 0;
        slot->unk_15 = 0;
        slot->unk_14 = 0;
        slot->unk_16 = 0;
        slot->unk_17 = 0;
        slot++;
    } while (slot != &phone->unk_08[10]);
    phone->unk_170.unk_00 = 0x80000000;
    phone->unk_170.unk_18 = 0;
    phone->unk_170.unk_1C = 0;
    phone->unk_170.unk_1E = 1;
    phone->unk_170.unk_1F = 0;
    phone->unk_170.unk_20 = 0x47;
    phone->unk_170.unk_04 = 0;
    phone->unk_170.unk_08 = 0;
    phone->unk_170.unk_0C = 0;
    phone->unk_170.unk_10 = 0;
    phone->unk_170.unk_15 = 0;
    phone->unk_170.unk_14 = 0;
    phone->unk_170.unk_16 = 0;
    phone->unk_170.unk_17 = 0;
    phone->unk_00         = 0;
    phone->unk_05         = 1;
    phone->unk_170.unk_1E = 0;
    phone->unk_04         = 0;
    phone->unk_170.unk_1C = 0;
    phone->unk_02         = 0;
    phone->unk_170.unk_18 = 0;
    phone->unk_195        = 0;
    phone->unk_170.unk_04 = 0;
    phone->unk_170.unk_08 = 0;
    phone->unk_170.unk_0C = 0;
    phone->unk_170.unk_10 = 0;
    phone->unk_170.unk_14 = 0;
    phone->unk_170.unk_15 = 0;
    phone->unk_170.unk_16 = 0;
    phone->unk_170.unk_17 = 0;
    i                     = 0;
    do {
        phone->unk_08[i].unk_00 = 0x80000000;
        phone->unk_08[i].unk_18 = 0;
        phone->unk_08[i].unk_1C = 0;
        phone->unk_08[i].unk_1E = 0;
        phone->unk_08[i].unk_04 = 0;
        phone->unk_08[i].unk_08 = 0;
        phone->unk_08[i].unk_0C = 0;
        phone->unk_08[i].unk_10 = 0;
        phone->unk_08[i].unk_1F = 1;
        phone->unk_08[i].unk_14 = 0;
        phone->unk_08[i].unk_15 = 0;
        phone->unk_08[i].unk_16 = 0;
        phone->unk_08[i].unk_17 = 0;
        i++;
    } while (i < 10);
}
