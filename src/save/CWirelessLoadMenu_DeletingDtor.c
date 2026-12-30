/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ActorList_DestroyAll(s32);
M2C_UNK Mem_Delete(void *);
extern u8 CMenu_vtable;
extern s32 gScreen;
extern u8 gActorLists;
extern u8 ILoadSaveMenu_vtable;
extern u8 data_ov008_0214b150;
extern u8 CWirelessLoadMenu_vtable;
extern u8 data_ov008_0214b1b8;

/* Deleting destructor of the wireless play load menu: destroys the sprites of the current screen and frees the
 * memory. */
void *CWirelessLoadMenu_DeletingDtor(void *self) {
    *(void **) self                 = &CWirelessLoadMenu_vtable;
    *(void **) ((u8 *) self + 0x24) = &data_ov008_0214b1b8;
    *(void **) self                 = &ILoadSaveMenu_vtable;
    *(void **) ((u8 *) self + 0x24) = &data_ov008_0214b150;
    ActorList_DestroyAll(gScreen * 0x34 + (s32) &gActorLists);
    *(void **) self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
