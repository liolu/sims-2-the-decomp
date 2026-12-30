#include "m2c.h"

typedef struct Func0200E330Obj {
    u8 unk_000[0x222];
    u16 unk_222;
} Func0200E330Obj;

/* Returns the texture file of the player Sim's top clothes (+0x222). */
u16 CActorHero_GetTopTexture(void *self) {
    Func0200E330Obj *obj = self;

    return obj->unk_222;
}
