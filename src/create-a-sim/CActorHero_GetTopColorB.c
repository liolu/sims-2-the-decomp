#include "m2c.h"

typedef struct Func0200E428Obj {
    u8 unk_000[0x22C];
    u16 unk_22C;
} Func0200E428Obj;

/* Returns the second color of the player Sim's top clothes (+0x22C). */
u16 CActorHero_GetTopColorB(void *self) {
    Func0200E428Obj *obj = self;

    return obj->unk_22C;
}
