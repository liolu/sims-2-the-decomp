#include "m2c.h"

typedef struct Func0200E41CObj {
    u8 unk_000[0x22E];
    u16 unk_22E;
} Func0200E41CObj;

/* Returns the third color of the player Sim's bottom clothes (+0x22E). */
u16 CActorHero_GetBottomColorC(void *self) {
    Func0200E41CObj *obj = self;

    return obj->unk_22E;
}
