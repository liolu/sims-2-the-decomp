/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
M2C_UNK ModelAnimSlot_Release(void *);
M2C_UNK NNS_G3dRenderObjRemoveAnmObj(void *, s32);

typedef struct {
    s32 a;
    s32 b;
} S8;

/* Detaches and frees the 4 extra animations (slots +0x84, ids 0xC8 to 0xCB) and clears bit 0x80. */
void ModelAnim_StopExtras(ModelAnim *anim) {
    volatile s32 buf[1];
    s32 slotIndex;
    u8 *slot;
    u8 *p4;
    s32 animObject;

    if ((((u32) (anim->flags << 0x18)) >> 0x1F) != 1) {
        return;
    }
    slot      = (u8 *) anim + 0x84;
    slotIndex = 0;
    do {
        animObject = ((S8 *) ((u8 *) anim + 0x84))[slotIndex].a;
        if (animObject != 0) {
            NNS_G3dRenderObjRemoveAnmObj((u8 *) anim + 4, animObject);
            ModelAnimSlot_Release(slot);
        }
        slotIndex += 1;
        slot += 8;
    } while (slotIndex < 4);
    anim->flags = (u16) (anim->flags & ~0x80);
}
