#include "m2c.h"

extern M2C_UNK gRtcWork;

/* Library function: callback that receives the result of a real time clock request. */
void RtcGetResultCallback(s32 result) {
    M2C_FIELD(&gRtcWork, s32 *, 0x20) = result;
}
