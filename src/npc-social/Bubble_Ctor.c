#include "m2c.h"

typedef struct Func020887ECObj {
    s32 unk_0;
    s16 unk_4;
} Func020887ECObj;

/* Constructor of a character's bubble (actor+0x214): no image, inactive. */
void Bubble_Ctor(void *arg0) {
    Func020887ECObj *obj = arg0;
    obj->unk_0           = 0;
    obj->unk_4           = 0;
}
