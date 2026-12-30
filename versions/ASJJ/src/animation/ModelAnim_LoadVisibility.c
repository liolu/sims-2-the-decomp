/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern void ModelAnimSlot_Load(void *, u16, void *, s32);
extern void NNS_G3dRenderObjAddAnmObj(void *, s32);

/* Loads and attaches the model's visibility animation (id 0x74 of its table) if not already done; required before
 * hiding nodes. */
u32 ModelAnim_LoadVisibility(void *anim) {
    s32 i;
    u16 animCount;
    u8 *entry;
    u8 *animTable;
    u16 animId;
    u32 r;
    u32 flag;

    flag = (u32) (*(u16 *) ((u8 *) anim + 0xAC) << 0x1A) >> 0x1F;
    if (flag != 0) {
        return flag;
    }
    animCount = *(u16 *) ((u8 *) anim + 0xAE);
    i         = 0;
    if ((s32) animCount <= 0) {
        return flag;
    }
    animTable = *(u8 **) ((u8 *) anim + 0x68);
    entry     = animTable;
    do {
        animId = *(u16 *) entry;
        if (animId == 0x74) {
            u8 *t = *(u8 **) ((u8 *) anim + 0x5C);
            ModelAnimSlot_Load((u8 *) anim + 0x7C, *(u16 *) (animTable + i * 6 + 2),
                               t + *(s32 *) (t + *(u16 *) (t + 0xE) + 0xC), 0);
            NNS_G3dRenderObjAddAnmObj((u8 *) anim + 4, *(s32 *) ((u8 *) anim + 0x7C));
            r                             = *(u16 *) ((u8 *) anim + 0xAC) | 0x20;
            *(u16 *) ((u8 *) anim + 0xAC) = r;
            return r;
        }
        i += 1;
        entry += 6;
    } while (i < (s32) animCount);
    return animId;
}
