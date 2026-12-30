/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Set(s32, M2C_UNK, M2C_UNK);

/* Date and time structure constructor: zeroes its fields. */
s32 Time_DateTimeCtor(s32 self) {
    Mem_Set(self, 0, 0x10);
    Mem_Set(self + 0x10, 0, 0xC);
    return self;
}
