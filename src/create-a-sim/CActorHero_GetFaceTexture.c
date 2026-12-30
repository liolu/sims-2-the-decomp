#include "m2c.h"

typedef struct Func0200E3A0Obj {
    u8 unk_000[0x220];
    u16 unk_220;
} Func0200E3A0Obj;

/* Returns the face texture file of the player Sim (+0x220). */
u16 CActorHero_GetFaceTexture(void *self) {
    Func0200E3A0Obj *obj = self;

    return obj->unk_220;
}
