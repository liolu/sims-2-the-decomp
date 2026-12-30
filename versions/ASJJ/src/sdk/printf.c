/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 OS_TryLockMutex(M2C_UNK *);
M2C_UNK OS_UnlockMutex(M2C_UNK *);
M2C_UNK OS_LockMutex(M2C_UNK *);
s32 __pformatter(M2C_UNK *, M2C_UNK *, s32, s32);
s32 fwide(M2C_UNK *, M2C_UNK);
extern M2C_UNK data_02138898;
extern M2C_UNK gOsThreadInfo;
extern M2C_UNK data_02149230;
extern M2C_UNK data_02149254;
extern M2C_UNK data_021492b4;
extern M2C_UNK __FileWrite;

/* Writes formatted text to the standard output under the protection of its lock; returns the number of characters
 * or -1 on error. */
s32 printf(volatile s32 format, volatile s32 a1, volatile s32 a2, volatile s32 a3) {
    s32 temp_r0;
    s32 temp_r4;

    if (fwide(&data_02138898, -1) >= 0) {
        return -1;
    }
    if (OS_TryLockMutex(&data_021492b4) == 0) {
        M2C_FIELD(&data_02149230, s32 *, 0xC) = (s32) M2C_FIELD(M2C_FIELD(&gOsThreadInfo, void **, 8), s32 *, 0x6C);
        M2C_FIELD(&data_02149254, s32 *, 0xC) = 1;
    } else if (M2C_FIELD(&data_02149230, s32 *, 0xC) == M2C_FIELD(M2C_FIELD(&gOsThreadInfo, void **, 8), s32 *, 0x6C)) {
        M2C_FIELD(&data_02149254, s32 *, 0xC) = (s32) (M2C_FIELD(&data_02149254, s32 *, 0xC) + 1);
    } else {
        OS_LockMutex(&data_021492b4);
        M2C_FIELD(&data_02149230, s32 *, 0xC) = (s32) M2C_FIELD(M2C_FIELD(&gOsThreadInfo, void **, 8), s32 *, 0x6C);
        M2C_FIELD(&data_02149254, s32 *, 0xC) = 1;
    }
    temp_r4                               = __pformatter(&__FileWrite, &data_02138898, format, ((s32) &format & ~3) + 4);
    temp_r0                               = M2C_FIELD(&data_02149254, s32 *, 0xC) - 1;
    M2C_FIELD(&data_02149254, s32 *, 0xC) = temp_r0;
    if (temp_r0 == 0) {
        OS_UnlockMutex(&data_021492b4);
    }
    return temp_r4;
}
