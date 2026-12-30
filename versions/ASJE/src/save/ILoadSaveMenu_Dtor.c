/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 ILoadSaveMenu_vtable;
extern u8 data_ov008_0214b010;
extern u8 CMenu_vtable;
extern u8 gScreen;
extern u8 gActorLists;
void ActorList_DestroyAll(void *);

/* Destructor of the common base of the load and save menus: destroys all the sprites of the current screen. */
void *ILoadSaveMenu_Dtor(void *self) {
    u8 *p;
    s32 screenIndex;
    u8 *actorList;
    p                 = (u8 *) self;
    *(u8 **) p        = &ILoadSaveMenu_vtable;
    *(u8 **) (p + 36) = &data_ov008_0214b010;
    screenIndex       = *(s32 *) &gScreen;
    actorList         = &gActorLists + screenIndex * 52;
    ActorList_DestroyAll(actorList);
    *(u8 **) p = &CMenu_vtable;
    return self;
}
