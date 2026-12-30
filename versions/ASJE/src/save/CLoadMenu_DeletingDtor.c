/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ActorList_DestroyAll(s32);
M2C_UNK Mem_Delete(void *);
extern u8 CMenu_vtable;
extern s32 gScreen;
extern u8 gActorLists;
extern u8 ILoadSaveMenu_vtable;
extern u8 data_ov008_0214b010;
extern u8 CLoadMenu_vtable;
extern u8 data_ov008_0214b044;

/* Deleting destructor of the load menu CLoadMenu: destroys the sprites of the current screen, then frees the
 * memory. */
void *CLoadMenu_DeletingDtor(void *self) {
    *(void **) self                 = &CLoadMenu_vtable;
    *(void **) ((u8 *) self + 0x24) = &data_ov008_0214b044;
    *(void **) self                 = &ILoadSaveMenu_vtable;
    *(void **) ((u8 *) self + 0x24) = &data_ov008_0214b010;
    ActorList_DestroyAll(gScreen * 0x34 + (s32) &gActorLists);
    *(void **) self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
