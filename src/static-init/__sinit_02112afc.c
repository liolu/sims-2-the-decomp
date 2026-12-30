/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Entry0213d7b8 {
    u8 unk0[0x10];
    s32 unk10;
    s32 unk14;
    u8 unk18[0x18];
} Entry0213d7b8;

extern Entry0213d7b8 gSaveSlots[];
extern Entry0213d7b8 gSaveSlotsEnd[];

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: sets fields +0x10 and +0x14 of every entry from gSaveSlots to gSaveSlotsEnd to 0x80000000. */
__declspec(INIT) void __sinit_02112afc(void) {
    Entry0213d7b8 *slot = gSaveSlots;
    do {
        slot->unk10 = 0x80000000;
        slot->unk14 = 0x80000000;
        slot++;
    } while (slot != gSaveSlotsEnd);
}
