#include "m2c.h"

M2C_UNK OSi_DoUnlockByWord(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

/* Library function: releases a lock word. */
void OS_UnlockByWord(M2C_UNK lockId, M2C_UNK lockWord, M2C_UNK ctrlFunc) {
    OSi_DoUnlockByWord(lockId, lockWord, ctrlFunc, 0);
}
