/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Shows (visible = 1) or hides (visible = 0) model node node by changing its nodeMask in the loaded visibility
 * animation. */
void ModelAnim_SetNodeVisible(ModelAnim *anim, u32 node, s32 visible) {
    u8 *p;
    u8 *visData;
    u32 nodeMask;
    u32 wordIndex;

    if ((((u32) (anim->flags << 26)) >> 31) != 1) {
        return;
    }
    p       = anim->unk_1C;
    visData = *(u8 **) (p + 0x8);
    if (visData == 0) {
        return;
    }
    wordIndex = node >> 5;
    nodeMask  = 1u << (node & 0x1F);
    if (visible == 0) {
        *(u32 *) (visData + 0xC + wordIndex * 4) &= ~nodeMask;
        return;
    }
    *(u32 *) (visData + 0xC + wordIndex * 4) |= nodeMask;
}
