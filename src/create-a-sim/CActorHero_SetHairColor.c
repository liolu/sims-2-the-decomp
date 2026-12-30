/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0200ea28Obj {
    u8 unk_000[0x236];
    u16 unk_236;
} Func0200ea28Obj;

M2C_UNK CActorHero_LoadPartPalette(void *, M2C_UNK, s32);

/* Changes the hair color of the player Sim (+0x236) and reloads its palette from file 0x607; arg2 forces the
 * update. */
void CActorHero_SetHairColor(void *self, u16 color, s32 arg2) {
    Func0200ea28Obj *obj = self;

    if ((arg2 == 0) && (obj->unk_236 == color)) {
        return;
    }
    obj->unk_236 = color;
    CActorHero_LoadPartPalette(obj, 0, 0x607);
}
