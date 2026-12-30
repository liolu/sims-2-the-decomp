/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021300b8[];
extern u8 CControllerManager_CountNodes[];
extern u8 CControllerManager_FindNode[];
extern u8 CControllerManager_GetPrev[];
extern u8 CControllerManager_GetNext[];
extern u8 CControllerManager_Clear[];
extern u8 CControllerManager_DeletingDtor[];
extern u8 CControllerManager_Dtor[];
extern u8 CListManager_RemoveNode[];
extern u8 CListManager_Find[];
extern u8 CListManager_AddHead[];
extern u8 CListManagerParallel_UnlinkNode[];
extern u8 CListManagerParallel_InsertParallel[];
extern u8 CListManagerParallel_InitNodeBlock[];
extern u8 CListManagerParallel_Grow[];
extern u8 CListManagerParallel_ClearCounters[];
extern u8 CListManagerParallel_Remove[];
extern u8 CListManagerParallel_AddParallel[];
extern u8 CListManagerParallel_Add[];

u32 data_021300f8[8]              = {0x4C433032, 0x4D747369, 0x67616E61, 0x61507265,
                                     0x6C6C6172, 0x00006C65, 0x00000000, (u32) &data_021300b8};
u32 CControllerManager_vtable[18] = {(u32) &CControllerManager_Dtor,
                                     (u32) &CControllerManager_DeletingDtor,
                                     (u32) &CListManagerParallel_Add,
                                     (u32) &CListManagerParallel_Remove,
                                     (u32) &CListManager_RemoveNode,
                                     (u32) &CListManager_AddHead,
                                     (u32) &CListManager_Find,
                                     (u32) &CControllerManager_Clear,
                                     (u32) &CControllerManager_GetNext,
                                     (u32) &CControllerManager_GetPrev,
                                     (u32) &CListManagerParallel_UnlinkNode,
                                     (u32) &CListManagerParallel_Grow,
                                     (u32) &CListManagerParallel_InitNodeBlock,
                                     (u32) &CControllerManager_CountNodes,
                                     (u32) &CListManagerParallel_AddParallel,
                                     (u32) &CListManagerParallel_ClearCounters,
                                     (u32) &CControllerManager_FindNode,
                                     (u32) &CListManagerParallel_InsertParallel};
