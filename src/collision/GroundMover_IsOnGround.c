#include "m2c.h"

typedef struct Func020DAC18Obj {
    u8 unk_00[0x14];
    u8 unk_14;
} Func020DAC18Obj;

/* Returns byte +0x14 of the mover (CActor+0x34): 1 when the actor is on the ground, else 0 and gravity applies. */
u8 GroundMover_IsOnGround(void *mover) {
    Func020DAC18Obj *obj = mover;

    return obj->unk_14;
}
