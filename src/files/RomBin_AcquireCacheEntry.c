/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct Func02042e24Obj {
    s32 w0;
    s32 w1;
    u32 lo : 16;
    u32 cnt : 7;
    u32 flag : 1;
    u32 hi : 8;
} Func02042e24Obj;
typedef struct Func02042e24Ref {
    u8 unk_00[0x10];
    Func02042e24Obj *unk_10;
} Func02042e24Ref;
M2C_UNK RomBin_TreeFind(Func02042e24Ref **, M2C_UNK, s16 *);

/* Returns the data of cached fileId fileId; addRef = 1 adds a reference, 0 restarts the countdown. */
s32 RomBin_AcquireCacheEntry(M2C_UNK arg0, s16 fileId, s32 addRef) {
    Func02042e24Ref *sp4;
    s16 sp0;
    Func02042e24Obj *entry;
    sp0 = fileId;
    RomBin_TreeFind(&sp4, arg0, &sp0);
    entry = sp4->unk_10;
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
