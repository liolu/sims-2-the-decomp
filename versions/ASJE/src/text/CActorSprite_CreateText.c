/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void *CActorSprite_CtorAlloc(void *, M2C_UNK);
M2C_UNK CActorSprite_RenderText(void *, M2C_UNK);
void *Mem_New(M2C_UNK, M2C_UNK, M2C_UNK);

/* Creates a sprite that displays a string; textRef points to the address of the string. */
void *CActorSprite_CreateText(M2C_UNK textRef) {
    void *newObject;
    void *var_r4;

    newObject = Mem_New(0x74, 0, 4);
    var_r4    = newObject;
    if (var_r4 != NULL) {
        var_r4 = CActorSprite_CtorAlloc(newObject, 0);
    }
    M2C_FIELD(var_r4, s32 *, 4)    = (s32) (M2C_FIELD(var_r4, s32 *, 4) | 0x200009);
    M2C_FIELD(var_r4, s8 *, 0x48)  = 1;
    M2C_FIELD(var_r4, s32 *, 0x10) = (s32) (M2C_FIELD(var_r4, s32 *, 0x10) & ~0x2000);
    M2C_FIELD(var_r4, s32 *, 0x14) = (s32) (M2C_FIELD(var_r4, s32 *, 0x14) & ~0xC00);
    M2C_FIELD(var_r4, s32 *, 0x14) = (s32) (M2C_FIELD(var_r4, s32 *, 0x14) & ~0xF000);
    M2C_FIELD(var_r4, s32 *, 0x14) =
        (s32) ((M2C_FIELD(var_r4, s32 *, 0x14) & ~0x3FF) | (M2C_FIELD(var_r4, u16 *, 0x46) & 0x3FF));
    M2C_FIELD(var_r4, s32 *, 0x10) = (s32) ((M2C_FIELD(var_r4, s32 *, 0x10) & ~0xC000) | 0x4000);
    CActorSprite_RenderText(var_r4, textRef);
    return var_r4;
}
