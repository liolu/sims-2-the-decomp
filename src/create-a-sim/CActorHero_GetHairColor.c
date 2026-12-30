#include "m2c.h"

typedef struct Func0200EA1CObj {
    u8 unk_000[0x236];
    u16 unk_236;
} Func0200EA1CObj;

/* Returns the hair color of the player Sim (+0x236). */
u16 CActorHero_GetHairColor(void *self) {
    Func0200EA1CObj *obj = self;

    return obj->unk_236;
}
