/* compiler: 1.2/sp2p3 */
#include "classes.h"
typedef struct {
    s32 a;
    s32 b;
} E;
typedef struct {
    u8 pad[0x84];
    E e[4];
} S;

void NNS_G3dRenderObjRemoveAnmObj(u8 *a, s32 b);
void ModelAnimSlot_Release(u8 *p);
void Model_Unload(u8 *p);

/* Removes all animations, unloads the model and resets the animation table and queue; the object can then receive
 * another model. */
void ModelAnim_Unload(ModelAnim *anim) {
    s32 slotIndex;
    u8 *slot;
    u8 *q;

    if (anim->previousAnim != 0) {
        NNS_G3dRenderObjRemoveAnmObj((u8 *) anim + 4, anim->previousAnim);
        ModelAnimSlot_Release((u8 *) &anim->previousAnim);
    }
    if (anim->mainAnim != 0) {
        NNS_G3dRenderObjRemoveAnmObj((u8 *) anim + 4, anim->mainAnim);
        ModelAnimSlot_Release((u8 *) &anim->mainAnim);
    }
    if (((u32) (anim->flags << 26)) >> 31 == 1) {
        if (anim->visibilityAnim != 0) {
            NNS_G3dRenderObjRemoveAnmObj((u8 *) anim + 4, anim->visibilityAnim);
            ModelAnimSlot_Release((u8 *) &anim->visibilityAnim);
            anim->flags = (u16) (anim->flags & ~0x20);
        }
    }
    if (((u32) (anim->flags << 24)) >> 31 == 1) {
        slot      = (u8 *) anim + 0x84;
        slotIndex = 0;
        do {
            if (((S *) ((u8 *) anim))->e[slotIndex].a != 0) {
                NNS_G3dRenderObjRemoveAnmObj(((u8 *) anim) + 4, ((S *) ((u8 *) anim))->e[slotIndex].a);
                ModelAnimSlot_Release(slot);
            }
            slotIndex += 1;
            slot += 8;
        } while (slotIndex < 4);
        anim->flags = (u16) (anim->flags & ~0x80);
    }
    anim->flags = (u16) (anim->flags & ~0x10);
    Model_Unload(((u8 *) anim));
    anim->animCount    = 0;
    anim->animTable    = 0;
    anim->lastAnimId   = 0xFFFF;
    anim->currentIndex = 0;
    anim->queueHead    = 0;
    anim->queueCount   = 0;
    anim->flags        = 0;
    anim->flags        = (u16) (anim->flags | 0x40);
}
