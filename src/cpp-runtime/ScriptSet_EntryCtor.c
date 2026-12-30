#include "m2c.h"

typedef struct Func02052374Obj {
    s32 unk_00;
    s32 unk_04;
    s8 unk_08;
} Func02052374Obj;

/* Constructor of a 12-byte entry of a script set: two pointers and a type set to zero. */
void ScriptSet_EntryCtor(void *self) {
    Func02052374Obj *obj = self;

    obj->unk_00 = 0;
    obj->unk_04 = 0;
    obj->unk_08 = 0;
}
