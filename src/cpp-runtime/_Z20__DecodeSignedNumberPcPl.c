/* compiler: 1.2/sp2p3  */
#include "m2c.h"

/* MSL C++ exception runtime: decodes a packed signed number into result and returns the following address. */
void *_Z20__DecodeSignedNumberPcPl(void *data, s32 *result) {
    s8 temp_r3;
    u8 temp_ip;
    u8 temp_lr;

    temp_r3 = M2C_FIELD(data, s8 *, 0);
    if (!(temp_r3 & 1)) {
        *result = temp_r3 >> 1;
        return data + 1;
    }
    temp_lr = M2C_FIELD(data, u8 *, 1);
    if (!(temp_r3 & 2)) {
        *result = temp_lr | ((temp_r3 >> 2) << 8);
        return data + 2;
    }
    temp_ip = M2C_FIELD(data, u8 *, 2);
    if (!(temp_r3 & 4)) {
        *result = temp_ip | (((temp_r3 >> 3) << 0x10) | (temp_lr << 8));
        return data + 3;
    }
    *result = M2C_FIELD(data, u8 *, 3) | (((temp_r3 >> 3) << 0x18) | (temp_lr << 0x10) | (temp_ip << 8));
    return data + 4;
}
