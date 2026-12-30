#include "m2c.h"

typedef struct Func020FA0A4Obj {
    u8 unk_00[0x70];
    s32 unk_70;
} Func020FA0A4Obj;

/* Library function: returns the priority of a thread. */
s32 OS_GetThreadPriority(void *thread) {
    Func020FA0A4Obj *obj = thread;
    return obj->unk_70;
}
