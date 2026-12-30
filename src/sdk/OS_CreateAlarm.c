#include "m2c.h"

typedef struct Func020FBD18Obj {
    /* 0x0 */ s32 unk_00;
    /* 0x4 */ s32 unk_04;
    /* 0x8 */ s32 unk_08;
} Func020FBD18Obj;

/* Prepares an alarm before its use: zeroes the callback (+0x00) and the tag (+0x08). */
void OS_CreateAlarm(void *alarm) {
    Func020FBD18Obj *obj = alarm;

    obj->unk_00 = 0;
    obj->unk_08 = 0;
}
