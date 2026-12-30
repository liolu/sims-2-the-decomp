#include "m2c.h"

typedef struct Func0200E434Obj {
    u8 unk_000[0x22A];
    u16 unk_22A;
} Func0200E434Obj;

/* Returns the second color of the player Sim's bottom clothes (+0x22A). */
u16 CActorHero_GetBottomColorB(void *self) {
    Func0200E434Obj *obj = self;

    return obj->unk_22A;
}
