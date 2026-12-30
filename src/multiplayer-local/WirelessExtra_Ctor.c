/* compiler: 1.2/sp3 -O2,p */
#include "m2c.h"

/* Zeroes a 19-byte block of the wireless packet (3 bytes then 16); exact content unknown. */
void WirelessExtra_Ctor(void *block) {
    void *bytePtr;
    s32 index;
    index                     = 0;
    M2C_FIELD(block, s8 *, 0) = 0;
    M2C_FIELD(block, s8 *, 1) = 0;
    M2C_FIELD(block, s8 *, 2) = 0;
    do {
        bytePtr                     = (u8 *) block + index;
        M2C_FIELD(bytePtr, s8 *, 3) = 0;
        index += 1;
    } while (index < 0x10);
}
