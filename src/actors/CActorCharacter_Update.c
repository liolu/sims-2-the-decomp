/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0200ABD8Obj {
    u8 unk_000[0x214];
    u8 unk_214[4];
    u16 unk_218;
} Func0200ABD8Obj;

M2C_UNK CModelAnimActor_Update();
M2C_UNK Bubble_Update(void *, void *);

/* Character update: calls CModelAnimActor_Update, then updates the bubble/emote object at +0x214. */
void CActorCharacter_Update(Func0200ABD8Obj *self) {
    CModelAnimActor_Update();
    if (((u32) (self->unk_218 << 0x1F) >> 0x1F) != 1) {
        return;
    }
    Bubble_Update(self->unk_214, self);
}
