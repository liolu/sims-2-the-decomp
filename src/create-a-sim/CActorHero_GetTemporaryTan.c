#include "m2c.h"

typedef struct Func0200E938Obj {
    u8 unk_000[0x234];
    u16 unk_234;
} Func0200E938Obj;

/* Returns the temporary tan of the player Sim (+0x234). 0xFFFF means none. */
u16 CActorHero_GetTemporaryTan(void *self) {
    Func0200E938Obj *obj = self;

    return obj->unk_234;
}
