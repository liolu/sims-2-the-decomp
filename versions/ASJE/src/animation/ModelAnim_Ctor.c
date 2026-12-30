/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK ModelAnimSlot_Ctor(void *);
M2C_UNK Model_Ctor();
M2C_UNK __cxa_vec_ctor(void *, M2C_UNK, M2C_UNK, M2C_UNK (*)(void *), M2C_UNK *);
extern M2C_UNK ModelAnimSlot_Dtor;

/* Builds an empty animated model (0xC0 bytes, placed at +0x14C of 3D actors): speed 1.0, no animation, blending
 * enabled. */
void *ModelAnim_Ctor(void *modelAnim) {
    u8 *anim = (u8 *) modelAnim;
    Model_Ctor();
    *(s32 *) (anim + 0x68) = 0;
    ModelAnimSlot_Ctor(anim + 0x6C);
    ModelAnimSlot_Ctor(anim + 0x74);
    ModelAnimSlot_Ctor(anim + 0x7C);
    __cxa_vec_ctor(anim + 0x84, 4, 8, ModelAnimSlot_Ctor, &ModelAnimSlot_Dtor);
    *(s32 *) (anim + 0xA4) = 0;
    *(s32 *) (anim + 0xA8) = 0x1000;
    *(u16 *) (anim + 0xAE) = 0;
    *(u16 *) (anim + 0xB0) = 0;
    *(u16 *) (anim + 0xB2) = 0xFFFF;
    *(u8 *) (anim + 0xBE)  = 0;
    *(u8 *) (anim + 0xBF)  = 0;
    *(u16 *) (anim + 0xAC) = 0;
    *(u16 *) (anim + 0xAC) = *(u16 *) (anim + 0xAC) | 0x40;
    return modelAnim;
}
