/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

/* Gives the Bink file reader its buffer (buffer), its size rounded down to 0x1000 (bufferSize), the file size
 * (fileSize) and the simulated rate (simRate). */
void BinkFile_SetInfo(void *self, s32 buffer, s32 bufferSize, s32 fileSize, s32 simRate) {
    s32 rounded;

    M2C_FIELD(self, s32 *, 0xA4) = buffer;
    M2C_FIELD(self, s32 *, 0x9C) = buffer;
    rounded                      = bufferSize & ~0xFFF;
    M2C_FIELD(self, s32 *, 0xAC) = buffer;
    M2C_FIELD(self, s32 *, 0xA8) = (s32) (buffer + rounded);
    M2C_FIELD(self, s32 *, 0x40) = rounded;
    M2C_FIELD(self, s32 *, 0xA0) = rounded;
    M2C_FIELD(self, s32 *, 0x4C) = 0;
    M2C_FIELD(self, s32 *, 0xB8) = fileSize;
    M2C_FIELD(self, s32 *, 0xBC) = simRate;
}
