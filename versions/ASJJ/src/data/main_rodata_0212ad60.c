/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 AllocatorFreeForExpHeap[];
extern u8 AllocatorAllocForExpHeap[];
extern u8 DoTransfer2dObjCharSub[];
extern u8 DoTransfer2dObjOamSub[];
extern u8 DoTransfer2dBGExtPlttSub[];
extern u8 DoTransfer2dObjExtPlttSub[];
extern u8 DoTransfer2dBGPlttSub[];
extern u8 DoTransfer2dObjPlttSub[];
extern u8 DoTransfer2dBG3BmpSub[];
extern u8 DoTransfer2dBG2BmpSub[];
extern u8 DoTransfer2dBG3ScrSub[];
extern u8 DoTransfer2dBG2ScrSub[];
extern u8 DoTransfer2dBG1ScrSub[];
extern u8 DoTransfer2dBG0ScrSub[];
extern u8 DoTransfer2dBG3CharSub[];
extern u8 DoTransfer2dBG2CharSub[];
extern u8 DoTransfer2dBG1CharSub[];
extern u8 DoTransfer2dBG0CharSub[];
extern u8 DoTransfer2dObjCharMain[];
extern u8 DoTransfer2dObjOamMain[];
extern u8 DoTransfer2dBGExtPlttMain[];
extern u8 DoTransfer2dObjExtPlttMain[];
extern u8 DoTransfer2dBGPlttMain[];
extern u8 DoTransfer2dObjPlttMain[];
extern u8 DoTransfer2dBG3BmpMain[];
extern u8 DoTransfer2dBG2BmpMain[];
extern u8 DoTransfer2dBG3ScrMain[];
extern u8 DoTransfer2dBG2ScrMain[];
extern u8 DoTransfer2dBG1ScrMain[];
extern u8 DoTransfer2dBG0ScrMain[];
extern u8 DoTransfer2dBG3CharMain[];
extern u8 DoTransfer2dBG2CharMain[];
extern u8 DoTransfer2dBG1CharMain[];
extern u8 DoTransfer2dBG0CharMain[];
extern u8 DoTransfer3dClearImageDepth[];
extern u8 DoTransfer3dClearImageColor[];
extern u8 DoTransfer3dTexPltt[];
extern u8 DoTransfer3dTex[];

const u32 data_0212ad60[2]  = {(u32) &AllocatorAllocForExpHeap, (u32) &AllocatorFreeForExpHeap};
const u32 data_0212ad68[36] = {(u32) &DoTransfer3dTex,
                               (u32) &DoTransfer3dTexPltt,
                               (u32) &DoTransfer3dClearImageColor,
                               (u32) &DoTransfer3dClearImageDepth,
                               (u32) &DoTransfer2dBG0CharMain,
                               (u32) &DoTransfer2dBG1CharMain,
                               (u32) &DoTransfer2dBG2CharMain,
                               (u32) &DoTransfer2dBG3CharMain,
                               (u32) &DoTransfer2dBG0ScrMain,
                               (u32) &DoTransfer2dBG1ScrMain,
                               (u32) &DoTransfer2dBG2ScrMain,
                               (u32) &DoTransfer2dBG3ScrMain,
                               (u32) &DoTransfer2dBG2BmpMain,
                               (u32) &DoTransfer2dBG3BmpMain,
                               (u32) &DoTransfer2dObjPlttMain,
                               (u32) &DoTransfer2dBGPlttMain,
                               (u32) &DoTransfer2dObjExtPlttMain,
                               (u32) &DoTransfer2dBGExtPlttMain,
                               (u32) &DoTransfer2dObjOamMain,
                               (u32) &DoTransfer2dObjCharMain,
                               (u32) &DoTransfer2dBG0CharSub,
                               (u32) &DoTransfer2dBG1CharSub,
                               (u32) &DoTransfer2dBG2CharSub,
                               (u32) &DoTransfer2dBG3CharSub,
                               (u32) &DoTransfer2dBG0ScrSub,
                               (u32) &DoTransfer2dBG1ScrSub,
                               (u32) &DoTransfer2dBG2ScrSub,
                               (u32) &DoTransfer2dBG3ScrSub,
                               (u32) &DoTransfer2dBG2BmpSub,
                               (u32) &DoTransfer2dBG3BmpSub,
                               (u32) &DoTransfer2dObjPlttSub,
                               (u32) &DoTransfer2dBGPlttSub,
                               (u32) &DoTransfer2dObjExtPlttSub,
                               (u32) &DoTransfer2dBGExtPlttSub,
                               (u32) &DoTransfer2dObjOamSub,
                               (u32) &DoTransfer2dObjCharSub};
