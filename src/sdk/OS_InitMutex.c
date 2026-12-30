#include "m2c.h"

typedef struct Func020fae14Obj {
    s16 unk_00;
    u8 unk_02[0x2];
    s32 unk_04;
    s32 unk_08;
} Func020fae14Obj;

/* Library function: initializes a mutex. */
void OS_InitMutex(Func020fae14Obj *mutex) {
    mutex->unk_00 = 0;
    mutex->unk_04 = 0;
    mutex->unk_08 = 0;
}
