/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Entry02139f44 {
    s32 unk0;
    s32 unk4;
    u16 unk8;
    u8 unkA;
    u8 unkB;
} Entry02139f44;

extern s32 data_02139f40;
extern Entry02139f44 data_02139f44[];
extern Entry02139f44 gGame[];

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: zeroes data_02139f40 and the table after it, from data_02139f44 up to gGame. */
__declspec(INIT) void __sinit_021129ac(void) {
    Entry02139f44 *entry;
    data_02139f40 = 0;
    entry         = data_02139f44;
    do {
        entry->unk0 = 0;
        entry->unk4 = 0;
        entry->unk8 = 0;
        entry->unkA = 0;
        entry->unkB = 0;
        entry++;
    } while (entry != gGame);
}
