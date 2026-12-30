#include "m2c.h"

extern s32 data_02142d74;
extern s32 data_02142d78;
extern s32 data_02142d7c;

/* Initializes an actor's ground mover: body and box 0, ground snap over 3 units (+8), slope limit 0xB33 (+0xC),
 * step of one unit (+0x10), not on the ground. */
void GroundMover_Ctor(void *mover) {
    M2C_FIELD(mover, s32 *, 0)    = 0;
    M2C_FIELD(mover, s32 *, 4)    = 0;
    M2C_FIELD(mover, s32 *, 8)    = (s32) data_02142d78;
    M2C_FIELD(mover, s32 *, 0xC)  = (s32) data_02142d74;
    M2C_FIELD(mover, s32 *, 0x10) = (s32) data_02142d7c;
    M2C_FIELD(mover, s8 *, 0x14)  = 0;
    M2C_FIELD(mover, s32 *, 0x18) = 0;
    M2C_FIELD(mover, s32 *, 0x1C) = 0;
    M2C_FIELD(mover, s32 *, 0x20) = 0;
}
