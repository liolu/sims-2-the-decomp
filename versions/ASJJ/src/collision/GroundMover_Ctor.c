#include "m2c.h"

extern s32 data_021429d4;
extern s32 data_021429d8;
extern s32 data_021429dc;

/* Initializes an actor's ground mover: body and box 0, ground snap over 3 units (+8), slope limit 0xB33 (+0xC),
 * step of one unit (+0x10), not on the ground. */
void GroundMover_Ctor(void *mover) {
    M2C_FIELD(mover, s32 *, 0)    = 0;
    M2C_FIELD(mover, s32 *, 4)    = 0;
    M2C_FIELD(mover, s32 *, 8)    = (s32) data_021429d8;
    M2C_FIELD(mover, s32 *, 0xC)  = (s32) data_021429d4;
    M2C_FIELD(mover, s32 *, 0x10) = (s32) data_021429dc;
    M2C_FIELD(mover, s8 *, 0x14)  = 0;
    M2C_FIELD(mover, s32 *, 0x18) = 0;
    M2C_FIELD(mover, s32 *, 0x1C) = 0;
    M2C_FIELD(mover, s32 *, 0x20) = 0;
}
