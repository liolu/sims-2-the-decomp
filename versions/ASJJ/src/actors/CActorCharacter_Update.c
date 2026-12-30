/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CModelAnimActor_Update();
M2C_UNK Bubble_Update(void *, void *);

/* Character update: calls CModelAnimActor_Update, then updates the bubble/emote object at +0x214. */
void CActorCharacter_Update(CActorCharacter *self) {
    CModelAnimActor_Update();
    if (((u32) (self->unk_218 << 0x1F) >> 0x1F) != 1) {
        return;
    }
    Bubble_Update((u8 *) self + 0x214, self);
}
