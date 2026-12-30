/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gWorld;
extern u8 gScreen;
extern u8 gActorLists;
void Bg_ResetAllLayers(void);
void ActorList_DestroyAll(void *);
void State_SetInputLock(void *, s32, s32);

/* Closes the shop: resets the backgrounds, destroys all the sprites of the current screen and gives control back
 * to the player. */
void CBuyMenu_Stop(void) {
    s32 screen;
    u8 *actorList;
    u8 *world;
    Bg_ResetAllLayers();
    screen    = *(s32 *) &gScreen;
    actorList = &gActorLists + screen * 52;
    ActorList_DestroyAll(actorList);
    world = *(u8 **) &gWorld;
    State_SetInputLock(*(void **) (world + 248), 0, 0);
}
