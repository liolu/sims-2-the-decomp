/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0209ba0cObj {
    u8 unk_00[0x18];
    s8 unk_18;
} Func0209ba0cObj;

void Zone_BaseCtor(void *);

/* Constructor of a type 0 zone, where NPCs pick a random point to wander to. */
void *Zone_CtorWander(void *arg0) {
    Func0209ba0cObj *obj = (Func0209ba0cObj *) arg0;

    Zone_BaseCtor(obj);
    obj->unk_18 = 0;
    return obj;
}
