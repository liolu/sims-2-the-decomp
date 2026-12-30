#include "m2c.h"

/* Constructor of the global Bink video player: no file open, fields set to zero. */
void Video_Ctor(void *player) {
    M2C_FIELD(player, s32 *, 0x28) = 0;
    M2C_FIELD(player, s32 *, 0x2C) = 0;
    M2C_FIELD(player, s32 *, 0x30) = 0;
    M2C_FIELD(player, s32 *, 0x34) = 0;
    M2C_FIELD(player, s32 *, 0x38) = 0;
    M2C_FIELD(player, s32 *, 0x3C) = 0;
    M2C_FIELD(player, s32 *, 0x40) = 0;
    M2C_FIELD(player, s32 *, 0x44) = 0;
    M2C_FIELD(player, s32 *, 0x48) = 0;
    M2C_FIELD(player, s32 *, 0x4C) = 0;
    M2C_FIELD(player, s32 *, 0x50) = 0;
    M2C_FIELD(player, s32 *, 0x54) = 0;
    M2C_FIELD(player, s32 *, 0x10) = 0;
    M2C_FIELD(player, s32 *, 0x18) = 0;
    M2C_FIELD(player, s32 *, 0x1C) = 0;
}
