#include "m2c.h"

M2C_UNK Actor_FacePosition(M2C_UNK, s32);

/* Turns actor arg0 to face actor arg1, using arg1's position (+0x78). */
void Actor_FaceActor(M2C_UNK arg0, s32 arg1) {
    Actor_FacePosition(arg0, arg1 + 0x78);
}
