#include "m2c.h"

typedef struct Func0200E86CObj {
    u8 unk_000[0x226];
    u16 unk_226;
} Func0200E86CObj;

/* Returns the first color of the player Sim's top clothes (+0x226). */
u16 CActorHero_GetTopColorA(void *self) {
    Func0200E86CObj *obj = self;

    return obj->unk_226;
}
