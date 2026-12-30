/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

void *CListManager_GetHead(s32);
extern s32 gScreen;
extern M2C_UNK gActorLists;

/* Counts the NPCs (actors of type 2) in the room, so as not to exceed the gRoomMaxNpcs limit. */
s32 World_CountNpcs(void) {
    s32 npcCount;
    CActor *actor;
    void *node;

    npcCount = 0;
    node     = CListManager_GetHead((gScreen * 0x34) + (s32) &gActorLists);
    if (node != NULL) {
        do {
            actor = M2C_FIELD(node, void **, 0);
            node  = M2C_FIELD(node, void **, 4);
            if (actor->type == 2) {
                npcCount += 1;
            }
        } while (node != NULL);
    }
    return npcCount;
}
