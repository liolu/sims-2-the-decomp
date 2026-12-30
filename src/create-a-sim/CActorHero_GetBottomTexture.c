#include "m2c.h"

typedef struct Func0200E2C0Obj {
    u8 unk_000[0x224];
    u16 unk_224;
} Func0200E2C0Obj;

/* Returns the texture file of the player Sim's bottom clothes (+0x224). */
u16 CActorHero_GetBottomTexture(void *self) {
    Func0200E2C0Obj *obj = self;

    return obj->unk_224;
}
