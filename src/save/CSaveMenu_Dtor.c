/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ActorList_DestroyAll(s32);
extern u8 CMenu_vtable;
extern s32 gScreen;
extern u8 gActorLists;
extern u8 ILoadSaveMenu_vtable;
extern u8 data_ov008_0214b150;
extern u8 CSaveMenu_vtable;
extern u8 data_ov008_0214b1ec;

/* Destructor of the save menu CSaveMenu: destroys all sprites of the current screen and restores the CMenu vtable. */
void *CSaveMenu_Dtor(void *self) {
    *(void **) self                 = &CSaveMenu_vtable;
    *(void **) ((u8 *) self + 0x24) = &data_ov008_0214b1ec;
    *(void **) self                 = &ILoadSaveMenu_vtable;
    *(void **) ((u8 *) self + 0x24) = &data_ov008_0214b150;
    ActorList_DestroyAll(gScreen * 0x34 + (s32) &gActorLists);
    *(void **) self = &CMenu_vtable;
    return self;
}
