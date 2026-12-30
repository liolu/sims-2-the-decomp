#include "m2c.h"

typedef struct Func0209B9D8Obj {
    u8 unk_00[0x19];
    s8 unk_19;
    s8 unk_1A;
} Func0209B9D8Obj;

/* Sets the destination of an exit zone: room = room (+0x19), entrance = entrance number in that room (+0x1A). */
void ZoneExit_SetDestination(void *arg0, s8 room, s8 entrance) {
    Func0209B9D8Obj *obj = arg0;

    obj->unk_19 = room;
    obj->unk_1A = entrance;
}
