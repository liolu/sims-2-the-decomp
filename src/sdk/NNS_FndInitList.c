#include "m2c.h"

typedef struct Func020ec5b8Obj {
    s32 unk_00;
    s32 unk_04;
    s16 unk_08;
    s16 unk_0A;
} Func020ec5b8Obj;

/* Library function: initializes a list whose link is at offset linkOffset of the objects. */
void NNS_FndInitList(void *list, s16 linkOffset) {
    Func020ec5b8Obj *obj = list;

    obj->unk_00 = 0;
    obj->unk_04 = 0;
    obj->unk_08 = 0;
    obj->unk_0A = linkOffset;
}
