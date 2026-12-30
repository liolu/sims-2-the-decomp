#include "m2c.h"

typedef struct Func0200E410Obj {
    u8 unk_000[0x230];
    u16 unk_230;
} Func0200E410Obj;

/* Returns the secondary color of the Hair page (+0x230), probably the one of the accessory. */
u16 CActorHero_GetHairAccessoryColor(void *self) {
    Func0200E410Obj *obj = self;

    return obj->unk_230;
}
