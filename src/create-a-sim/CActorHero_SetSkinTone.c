/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0200E9D0Obj {
    /* 0x000 */ u8 unk_00[0x232];
    /* 0x232 */ u16 unk_232;
} Func0200E9D0Obj;

M2C_UNK CActorHero_LoadPartPalette(void *, M2C_UNK, s32);

/* Changes the skin tone of the player Sim (+0x232) and reloads its palette from file 0x796; arg2 forces the
 * update. */
void CActorHero_SetSkinTone(void *self, u16 tone, s32 arg2) {
    Func0200E9D0Obj *obj = self;

    if ((arg2 == 0) && (obj->unk_232 == tone)) {
        return;
    }
    obj->unk_232 = tone;
    CActorHero_LoadPartPalette(obj, 1, 0x796);
}
