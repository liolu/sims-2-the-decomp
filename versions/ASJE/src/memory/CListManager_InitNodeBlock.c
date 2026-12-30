/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Chains together the nodes of the new block blockIndex and adds them to the free node reserve (+0x20). */
s32 CListManager_InitNodeBlock(CListManager *self, s32 blockIndex) {
    s32 prev;
    u16 nodeIndex;
    s32 node;
    u8 *ip;
    ip                                     = (u8 *) self + blockIndex * 4;
    node                                   = *(s32 *) (ip + 12);
    nodeIndex                              = 1;
    *(s32 *) ((u8 *) ((void *) self) + 32) = node;
    if ((s32) * (u8 *) &self->blockSize > 1) {
        do {
            prev                = node;
            node                = nodeIndex * 12 + *(s32 *) (ip + 12);
            *(s32 *) (prev + 4) = node;
            nodeIndex           = (u16) (nodeIndex + 1);
        } while ((s32) nodeIndex < (s32) * (u8 *) &self->blockSize);
    }
    *(s32 *) ((u8 *) ((void *) self) + 36) = node;
    self->capacity                         = (u16) (self->capacity + (u8) self->blockSize);
    return 1;
}
