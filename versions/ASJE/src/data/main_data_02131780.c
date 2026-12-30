/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0212ff70[];
extern u8 data_0212ff84[];
extern u8 data_02131844[];
extern u8 Screen_SetMainBrightness[];
extern u8 Screen_SetSubBrightness[];
extern u8 CListManager_CountNodes[];
extern u8 CListManager_InitNodeBlock[];
extern u8 CListManager_Grow[];
extern u8 CListManager_GetPrev[];
extern u8 CListManager_GetNext[];
extern u8 CListManager_Clear[];
extern u8 CListManager_UnlinkNode[];
extern u8 CListManager_RemoveNode[];
extern u8 CListManager_Remove[];
extern u8 CListManager_Find[];
extern u8 CListManager_AddHead[];
extern u8 CListManager_Add[];
extern u8 CListManager_DeletingDtor[];
extern u8 CListManager_Dtor[];
extern u8 CListManagerParallel_CountNodes[];
extern u8 CListManagerParallel_GetPrev[];
extern u8 CListManagerParallel_GetNext[];
extern u8 CListManagerParallel_FindParallel[];
extern u8 CListManagerParallel_UnlinkNode[];
extern u8 CListManagerParallel_InsertParallel[];
extern u8 CListManagerParallel_InitNodeBlock[];
extern u8 CListManagerParallel_Grow[];
extern u8 CListManagerParallel_ClearCounters[];
extern u8 CListManagerParallel_Remove[];
extern u8 CListManagerParallel_Clear[];
extern u8 CListManagerParallel_AddParallel[];
extern u8 CListManagerParallel_Add[];
extern u8 CListManagerParallel_DeletingDtor[];
extern u8 CListManagerParallel_Dtor[];

u32 data_02131780[4] = {(u32) &Screen_SetMainBrightness, (u32) &Screen_SetSubBrightness, 0x00000000, (u32) &data_0212ff70};
u32 CListManager_vtable[16]         = {(u32) &CListManager_Dtor,
                                       (u32) &CListManager_DeletingDtor,
                                       (u32) &CListManager_Add,
                                       (u32) &CListManager_Remove,
                                       (u32) &CListManager_RemoveNode,
                                       (u32) &CListManager_AddHead,
                                       (u32) &CListManager_Find,
                                       (u32) &CListManager_Clear,
                                       (u32) &CListManager_GetNext,
                                       (u32) &CListManager_GetPrev,
                                       (u32) &CListManager_UnlinkNode,
                                       (u32) &CListManager_Grow,
                                       (u32) &CListManager_InitNodeBlock,
                                       (u32) &CListManager_CountNodes,
                                       0x00000000,
                                       (u32) &data_0212ff84};
u32 CListManagerParallel_vtable[20] = {(u32) &CListManagerParallel_Dtor,
                                       (u32) &CListManagerParallel_DeletingDtor,
                                       (u32) &CListManagerParallel_Add,
                                       (u32) &CListManagerParallel_Remove,
                                       (u32) &CListManager_RemoveNode,
                                       (u32) &CListManager_AddHead,
                                       (u32) &CListManager_Find,
                                       (u32) &CListManagerParallel_Clear,
                                       (u32) &CListManagerParallel_GetNext,
                                       (u32) &CListManagerParallel_GetPrev,
                                       (u32) &CListManagerParallel_UnlinkNode,
                                       (u32) &CListManagerParallel_Grow,
                                       (u32) &CListManagerParallel_InitNodeBlock,
                                       (u32) &CListManagerParallel_CountNodes,
                                       (u32) &CListManagerParallel_AddParallel,
                                       (u32) &CListManagerParallel_ClearCounters,
                                       (u32) &CListManagerParallel_FindParallel,
                                       (u32) &CListManagerParallel_InsertParallel,
                                       0x00000000,
                                       (u32) &data_02131844};
