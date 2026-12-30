/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212ff78[];
extern u8 CControllerManager_GetPrev[];
extern u8 CControllerManager_GetNext[];
extern u8 CControllerManager_Clear[];
extern u8 CControllerManager_DeletingDtor[];
extern u8 CControllerManager_Dtor[];
extern u8 CListManager_RemoveNode[];
extern u8 CListManager_Find[];
extern u8 CListManager_AddHead[];
extern u8 CListManagerParallel_Remove[];
extern u8 CListManagerParallel_Add[];

u32 data_0212ffb8[8]              = {0x4C433032, 0x4D747369, 0x67616E61, 0x61507265,
                                     0x6C6C6172, 0x00006C65, 0x00000000, (u32) &data_0212ff78};
u32 CControllerManager_vtable[10] = {(u32) &CControllerManager_Dtor,    (u32) &CControllerManager_DeletingDtor,
                                     (u32) &CListManagerParallel_Add,   (u32) &CListManagerParallel_Remove,
                                     (u32) &CListManager_RemoveNode,    (u32) &CListManager_AddHead,
                                     (u32) &CListManager_Find,          (u32) &CControllerManager_Clear,
                                     (u32) &CControllerManager_GetNext, (u32) &CControllerManager_GetPrev};
