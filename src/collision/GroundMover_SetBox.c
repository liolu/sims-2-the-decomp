#include "m2c.h"

typedef struct Func020DAE48Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func020DAE48Obj;

/* Writes into +4 of the mover the pointer to the collision box (box) to use for the next move. */
void GroundMover_SetBox(void *mover, s32 box) {
    ((Func020DAE48Obj *) mover)->unk_04 = box;
}
