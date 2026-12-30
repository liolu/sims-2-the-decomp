/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK RomBin_TreeFind(void **, M2C_UNK, s16 *);
typedef struct {
    s32 w0;
    s32 w1;
    u32 lo : 16;
    u32 cnt : 7;
    u32 flag : 1;
    u32 hi : 8;
} S;

/* Returns the data of cached fileId fileId; addRef = 1 adds a reference, 0 restarts the countdown. */
s32 RomBin_AcquireCacheEntry(M2C_UNK arg0, s16 fileId, s32 addRef) {
    void *sp4;
    s16 sp0;
    S *entry;
    sp0 = fileId;
    RomBin_TreeFind(&sp4, arg0, &sp0);
    entry = (S *) M2C_FIELD(sp4, void **, 0x10);
    if (addRef != 0) {
        if (entry->flag == 0) {
            entry->flag = 1;
            entry->cnt  = 1;
        } else {
            entry->cnt = entry->cnt + 1;
        }
    } else {
        if (entry->flag == 0) {
            entry->cnt = 10;
        }
    }
    return entry->w0;
}
