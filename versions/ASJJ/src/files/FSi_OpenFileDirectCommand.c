#include "m2c.h"

/* Library function (cartridge files): command that opens a file from its start and end offsets. */
s32 FSi_OpenFileDirectCommand(void *file) {
    M2C_FIELD(file, s32 *, 0x20) = (s32) M2C_FIELD(file, s32 *, 0x2C);
    M2C_FIELD(file, s32 *, 0x28) = (s32) M2C_FIELD(file, s32 *, 0x2C);
    M2C_FIELD(file, s32 *, 0x24) = (s32) M2C_FIELD(file, s32 *, 0x30);
    M2C_FIELD(file, s32 *, 0x1C) = (s32) M2C_FIELD(file, s32 *, 0x34);
    return 0;
}
