#include "m2c.h"

typedef struct Func0200E944Obj {
    u8 unk_000[0x232];
    u16 unk_232;
} Func0200E944Obj;

/* Returns the skin tone chosen for the player Sim (+0x232). */
u16 CActorHero_GetSkinTone(void *self) {
    Func0200E944Obj *obj = self;
    return obj->unk_232;
}
