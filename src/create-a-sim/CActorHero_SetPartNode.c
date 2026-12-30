/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK ModelAnim_SetNodeVisible(s32, u8, M2C_UNK);

/* Shows model node node for part part (hair, top, bottom, head) and hides the old one, remembered at +0x23C. */
void CActorHero_SetPartNode(s32 hero, s32 part, s8 node) {
    s32 partNodes;

    partNodes = hero + 0x23C;
    ModelAnim_SetNodeVisible(hero + 0x14C, *(s8 *) (partNodes + part), 0);
    M2C_FIELD((hero + part), s8 *, 0x23C) = node;
    ModelAnim_SetNodeVisible(hero + 0x14C, *(s8 *) (partNodes + part), 1);
}