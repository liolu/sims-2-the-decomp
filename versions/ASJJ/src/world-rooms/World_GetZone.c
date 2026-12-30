/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void *CListManager_GetHead(s32);

/* Returns zoneIndex number zoneIndex among those of type type, or 0; type 0x12 walks the whole list at +0x34,
 * exits and triggers. */
void *World_GetZone(s32 world, s32 type, s32 zoneIndex) {
    void *node;
    void *entry;
    u16 count = 0;

    if (type == 0x12) {
        node = CListManager_GetHead(world + 0x34);
        while (node != NULL) {
            entry = *(void **) node;
            if (zoneIndex == count++) {
                return entry;
            }
            node = *(void **) ((u8 *) node + 4);
        }
    } else {
        node = CListManager_GetHead(world);
        while (node != NULL) {
            entry = *(void **) node;
            if (*(u8 *) ((u8 *) entry + 0x18) == type) {
                if (zoneIndex == count++) {
                    return entry;
                }
            }
            node = *(void **) ((u8 *) node + 4);
        }
    }
    return NULL;
}
