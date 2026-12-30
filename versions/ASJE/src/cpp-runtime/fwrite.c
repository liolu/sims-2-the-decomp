/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK data_02138c6c;
extern M2C_UNK data_02138cb8;
extern M2C_UNK data_02149618;
extern M2C_UNK gOsThreadInfo;
extern M2C_UNK data_021495d0;
extern M2C_UNK data_021495f4;
s32 OS_TryLockMutex(u8 *);
void OS_LockMutex(u8 *);
void OS_UnlockMutex(u8 *);
s32 __fwrite(u8 *, s32, s32, s32);

/* MSL C library function: writes itemCount items of itemSize bytes from buffer to the stream file. */
s32 fwrite(u8 *buffer, s32 itemSize, s32 itemCount, s32 file) {
    s32 idx;
    s32 res;
    u8 *ent;
    s32 cur;

    if (file == (s32) &data_02138c6c) {
        idx = 3;
    } else {
        idx = (file == (s32) &data_02138cb8) ? 4 : 5;
    }
    ent = (u8 *) &data_02149618 + idx * 0x14;
    if (OS_TryLockMutex(ent) == 0) {
        ((s32 *) &data_021495d0)[idx] = *(s32 *) (*(u8 **) ((u8 *) &gOsThreadInfo + 0x8) + 0x6C);
        ((s32 *) &data_021495f4)[idx] = 1;
    } else {
        cur = ((s32 *) &data_021495d0)[idx];
        if (cur == *(s32 *) (*(u8 **) ((u8 *) &gOsThreadInfo + 0x8) + 0x6C)) {
            ((s32 *) &data_021495f4)[idx] = ((s32 *) &data_021495f4)[idx] + 1;
        } else {
            OS_LockMutex(ent);
            ((s32 *) &data_021495d0)[idx] = *(s32 *) (*(u8 **) ((u8 *) &gOsThreadInfo + 0x8) + 0x6C);
            ((s32 *) &data_021495f4)[idx] = 1;
        }
    }
    res                           = __fwrite(buffer, itemSize, itemCount, file);
    ((s32 *) &data_021495f4)[idx] = ((s32 *) &data_021495f4)[idx] - 1;
    if (((s32 *) &data_021495f4)[idx] == 0) {
        OS_UnlockMutex(ent);
    }
    return res;
}
