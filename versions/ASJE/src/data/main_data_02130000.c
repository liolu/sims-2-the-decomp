/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CControllerManager_CountNodes[];
extern u8 CControllerManager_FindNode[];
extern u8 CListManagerParallel_UnlinkNode[];
extern u8 CListManagerParallel_InsertParallel[];
extern u8 CListManagerParallel_InitNodeBlock[];
extern u8 CListManagerParallel_Grow[];
extern u8 CListManagerParallel_ClearCounters[];
extern u8 CListManagerParallel_AddParallel[];

u32 data_02130000[8] = {(u32) &CListManagerParallel_UnlinkNode,    (u32) &CListManagerParallel_Grow,
                        (u32) &CListManagerParallel_InitNodeBlock, (u32) &CControllerManager_CountNodes,
                        (u32) &CListManagerParallel_AddParallel,   (u32) &CListManagerParallel_ClearCounters,
                        (u32) &CControllerManager_FindNode,        (u32) &CListManagerParallel_InsertParallel};
