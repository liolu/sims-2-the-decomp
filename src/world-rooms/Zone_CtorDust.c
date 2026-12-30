/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0209b358Obj {
    u8 unk_00[0x18];
    s8 unk_18;
} Func0209b358Obj;

void Zone_BaseCtor(void *);

/* Constructor of a type 1 zone, where the game spawns the dust piles (object 0x100). */
void *Zone_CtorDust(void *arg0) {
    Func0209b358Obj *obj = (Func0209b358Obj *) arg0;

    Zone_BaseCtor(obj);
    obj->unk_18 = 1;
    return obj;
}
