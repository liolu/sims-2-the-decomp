#include "m2c.h"

typedef struct Func0200F1C4Obj {
    u8 unk_000[0x240];
    u8 unk_240;
} Func0200F1C4Obj;

/* Returns the special outfit worn by the player Sim (+0x240): 0 none, 1 or 2. */
u8 CActorHero_GetSpecialOutfit(void *self) {
    Func0200F1C4Obj *obj = self;

    return obj->unk_240;
}
