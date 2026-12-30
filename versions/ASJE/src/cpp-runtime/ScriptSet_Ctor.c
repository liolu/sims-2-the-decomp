#include "m2c.h"

/* Constructor of a room script set (0x24 bytes): tables, counts and start flags set to zero. */
void ScriptSet_Ctor(void *self) {
    M2C_FIELD(self, s32 *, 4)    = 0;
    M2C_FIELD(self, s32 *, 8)    = 0;
    M2C_FIELD(self, s32 *, 0xC)  = 0;
    M2C_FIELD(self, s32 *, 0x10) = 0;
    M2C_FIELD(self, s32 *, 0x14) = 0;
    M2C_FIELD(self, s16 *, 0x18) = 0;
    M2C_FIELD(self, s16 *, 0x1A) = 0;
    M2C_FIELD(self, s16 *, 0x1C) = 0;
    M2C_FIELD(self, s16 *, 0x1E) = 0;
    M2C_FIELD(self, s16 *, 0x20) = 0;
    M2C_FIELD(self, s8 *, 0x22)  = 0;
    M2C_FIELD(self, s8 *, 0x23)  = 0;
}
