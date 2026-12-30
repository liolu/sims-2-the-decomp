#include "m2c.h"

typedef struct Func02044CD4Obj {
    s32 unk_00;
    s8 unk_04;
    s8 unk_05;
    s8 unk_06;
} Func02044CD4Obj;

/* Constructor of a collision shape group: pointer, count and type set to zero. */
void Collision_TranslateGroupCtor(void *group) {
    Func02044CD4Obj *obj = group;

    obj->unk_00 = 0;
    obj->unk_04 = 0;
    obj->unk_05 = 0;
    obj->unk_06 = 0;
}
