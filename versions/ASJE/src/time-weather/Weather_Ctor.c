/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Outdoor ambience constructor: ambience 1, transition finished, no background picture (0xFFFF). */
void Weather_Ctor(void *self) {
    M2C_FIELD(self, u32 *, 0)    = 0x1000;
    M2C_FIELD(self, u32 *, 4)    = 0;
    M2C_FIELD(self, u8 *, 8)     = 0;
    M2C_FIELD(self, u8 *, 9)     = 0;
    M2C_FIELD(self, u32 *, 0xC)  = 0;
    M2C_FIELD(self, u32 *, 0x10) = 0;
    M2C_FIELD(self, u8 *, 0x14)  = 1;
    M2C_FIELD(self, u8 *, 0x15)  = 1;
    M2C_FIELD(self, u32 *, 0x18) = 0;
    M2C_FIELD(self, u16 *, 0x1C) = 0xFFFF;
    M2C_FIELD(self, u8 *, 0x1E)  = 0;
    M2C_FIELD(self, u8 *, 0x1F)  = 0;
    M2C_FIELD(self, u8 *, 0x20)  = 0;
    M2C_FIELD(self, u8 *, 0x21)  = 0;
    M2C_FIELD(self, u8 *, 0x22)  = 1;
    M2C_FIELD(self, u8 *, 0x23)  = 0;
    M2C_FIELD(self, u32 *, 0x24) = 0;
}
