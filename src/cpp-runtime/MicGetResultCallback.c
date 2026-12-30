#include "m2c.h"

extern M2C_UNK gMicWork;

/* Library function: callback that receives the result of a microphone request. */
void MicGetResultCallback(s32 result) {
    M2C_FIELD(&gMicWork, s32 *, 0xC) = result;
}
