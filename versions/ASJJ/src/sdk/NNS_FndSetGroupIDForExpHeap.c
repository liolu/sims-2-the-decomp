/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "m2c.h"
/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* Sets the group groupId given to the next blocks allocated in the expanded heap heap (field +0x34) and returns
 * the old group. */
u16 NNS_FndSetGroupIDForExpHeap(u32 heap, u16 groupId) {
    u32 addr               = heap + 0x24;
    u16 old                = *(u16 *) (addr + 0x10);
    *(u16 *) (addr + 0x10) = groupId;
    return old;
}
