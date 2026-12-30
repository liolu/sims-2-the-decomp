/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020168a4Obj {
    u8 unk_00[0x14];
    s32 unk_14;
} Func020168a4Obj;

/* Sets the display priority of the sprite, 0 to 3, in bits 10 and 11 of +0x14. */
void CActorSprite_SetPriority(Func020168a4Obj *self, s32 priority) {
    self->unk_14 = (self->unk_14 & ~0xC00) | ((priority & 3) << 0xA);
}
