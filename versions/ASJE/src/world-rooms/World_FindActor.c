/* compiler: 1.2/sp2p3 */
#include "m2c.h"
void *CListManager_GetHead(s32);
extern s32 gScreen;
extern u8 gActorLists;

/* Returns the first actor of the room with type type and id actorId, or 0. */
void *World_FindActor(s32 unused, s32 type, s32 actorId) {
    u8 *node;
    u8 *actor;

    node = (u8 *) CListManager_GetHead((gScreen * 0x34) + (s32) &gActorLists);
    while (node != NULL) {
        actor = *(u8 **) node;
        if (type == *(u16 *) (actor + 0xC) && actorId == *(u16 *) (actor + 0xA)) {
            return actor;
        }
        node = *(u8 **) (node + 4);
    }
    return NULL;
}
