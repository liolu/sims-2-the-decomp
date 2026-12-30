/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void NNS_G3dRenderObjRemoveAnmObj(void *, s32);
void ModelAnimSlot_Release(void *);
void __cxa_vec_cleanup(void *, s32, s32, void *);
void *ModelAnimSlot_Dtor(void *);
s32 Model_Dtor(s32);

/* Animated model destructor: detaches and frees all its animations, then destroys the model. */
void *ModelAnim_Dtor(u8 *anim) {
    u32 animFlags;
    s32 i;
    u8 *slot;

    if (((ModelAnim *) anim)->previousAnim != 0) {
        NNS_G3dRenderObjRemoveAnmObj(anim + 4, ((ModelAnim *) anim)->previousAnim);
        ModelAnimSlot_Release((u8 *) &((ModelAnim *) anim)->previousAnim);
    }
    if (((ModelAnim *) anim)->mainAnim != 0) {
        NNS_G3dRenderObjRemoveAnmObj(anim + 4, ((ModelAnim *) anim)->mainAnim);
        ModelAnimSlot_Release((u8 *) &((ModelAnim *) anim)->mainAnim);
    }
    animFlags = ((ModelAnim *) anim)->flags;
    if (((animFlags << 0x1a) >> 0x1f) == 1) {
        if (((ModelAnim *) anim)->visibilityAnim != 0) {
            NNS_G3dRenderObjRemoveAnmObj(anim + 4, ((ModelAnim *) anim)->visibilityAnim);
            ModelAnimSlot_Release((u8 *) &((ModelAnim *) anim)->visibilityAnim);
            ((ModelAnim *) anim)->flags = ((ModelAnim *) anim)->flags & ~0x20;
        }
    }
    animFlags = ((ModelAnim *) anim)->flags;
    if (((animFlags << 0x18) >> 0x1f) == 1) {
        for (i = 0, slot = anim + 0x84; i < 4; i++, slot += 8) {
            if (((s32 *) anim)[0x21 + i * 2] != 0) {
                NNS_G3dRenderObjRemoveAnmObj(anim + 4, ((s32 *) anim)[0x21 + i * 2]);
                ModelAnimSlot_Release(slot);
            }
        }
        ((ModelAnim *) anim)->flags = ((ModelAnim *) anim)->flags & ~0x80;
    }
    ((ModelAnim *) anim)->flags = ((ModelAnim *) anim)->flags & ~0x10;
    __cxa_vec_cleanup(anim + 0x84, 4, 8, ModelAnimSlot_Dtor);
    ModelAnimSlot_Dtor((u8 *) &((ModelAnim *) anim)->visibilityAnim);
    ModelAnimSlot_Dtor((u8 *) &((ModelAnim *) anim)->previousAnim);
    ModelAnimSlot_Dtor((u8 *) &((ModelAnim *) anim)->mainAnim);
    Model_Dtor((s32) anim);
    return anim;
}
