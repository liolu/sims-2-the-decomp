#include "m2c.h"

typedef struct Func0209B9D0Obj {
    u8 unk_00[0x1C];
    s32 unk_1C;
} Func0209B9D0Obj;

/* Attaches the CActorMapExit door actor (door, kept at +0x1C) to the exit zone. */
void ZoneExit_SetDoor(void *arg0, s32 door) {
    ((Func0209B9D0Obj *) arg0)->unk_1C = door;
}
