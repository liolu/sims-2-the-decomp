/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 CListManager_GetCount(s32);
void *CListManager_GetHead();

/* Counts the zones of type type in the room; type 0x12 returns the whole list at +0x34, exits and script triggers
 * included. */
s32 World_GetZoneCount(s32 world, s32 type) {
    s32 count;
    void *zone;
    void *node;

    count = 0;
    if (type == 0x12) {
        count = CListManager_GetCount(world + 0x34);
    } else {
        node = CListManager_GetHead();
        if (node != NULL) {
            do {
                zone = M2C_FIELD(node, void **, 0);
                node = M2C_FIELD(node, void **, 4);
                if (type == M2C_FIELD(zone, u8 *, 0x18)) {
                    count += 1;
                }
            } while (node != NULL);
        }
    }
    return count;
}
