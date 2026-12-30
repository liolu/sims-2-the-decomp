#include "m2c.h"

typedef struct Func0200E7A0Obj {
    u8 unk_000[0x228];
    u16 unk_228;
} Func0200E7A0Obj;

/* Returns the first color of the player Sim's bottom clothes (+0x228). */
u16 CActorHero_GetBottomColorA(void *self) {
    Func0200E7A0Obj *obj = self;

    return obj->unk_228;
}
