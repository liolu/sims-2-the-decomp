/* compiler: 1.2/sp2p3  */
#include "m2c.h"

void *CActorSprite_CtorAlloc(void *, M2C_UNK);
M2C_UNK CActorSprite_RenderText(void *, M2C_UNK);
void *Mem_New(M2C_UNK, M2C_UNK, M2C_UNK);

typedef struct Func02018578Obj {
    u8 unk_00[4];
    s32 unk_04;
    u8 unk_08[8];
    s32 unk_10;
    s32 unk_14;
    u8 unk_18[0x2E];
    u16 unk_46;
    s8 unk_48;
} Func02018578Obj;

/* Creates a sprite that displays a string; textRef points to the address of the string. */
void *CActorSprite_CreateText(M2C_UNK textRef) {
    void *mem;
    Func02018578Obj *obj;

    mem = Mem_New(0x74, 0, 4);
    obj = mem;
    if (obj != NULL) {
        obj = CActorSprite_CtorAlloc(mem, 0);
    }
    obj->unk_04 = obj->unk_04 | 0x200009;
    obj->unk_48 = 1;
    obj->unk_10 = obj->unk_10 & ~0x2000;
    obj->unk_14 = obj->unk_14 & ~0xC00;
    obj->unk_14 = obj->unk_14 & ~0xF000;
    obj->unk_14 = (obj->unk_14 & ~0x3FF) | (obj->unk_46 & 0x3FF);
    obj->unk_10 = (obj->unk_10 & ~0xC000) | 0x4000;
    CActorSprite_RenderText(obj, textRef);
    return obj;
}
