/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov008_0214b0b8[];
extern u8 CSaveMenu_Dtor[];
extern u8 CSaveMenu_DeletingDtor[];
extern u8 CSaveMenu_OnSlotSelected[];
extern u8 CSaveMenu_Start[];
extern u8 ILoadSaveMenu_StartCardAccess[];
extern u8 ILoadSaveMenu_OnDone[];
extern u8 ILoadSaveMenu_Stop[];
extern u8 ILoadSaveMenu_Update[];
extern u8 ILoadSaveMenu_StartCardAccess_Thunk[];

u32 data_ov008_0214b1b8[3] = {(u32) &ILoadSaveMenu_StartCardAccess_Thunk, 0x00000000, (u32) &data_ov008_0214b0b8};
u32 CSaveMenu_vtable[10]   = {(u32) &CSaveMenu_Dtor,
                              (u32) &CSaveMenu_DeletingDtor,
                              (u32) &CSaveMenu_Start,
                              (u32) &ILoadSaveMenu_Update,
                              (u32) &ILoadSaveMenu_Stop,
                              (u32) &CSaveMenu_OnSlotSelected,
                              (u32) &ILoadSaveMenu_OnDone,
                              (u32) &ILoadSaveMenu_StartCardAccess,
                              0xFFFFFFDC,
                              (u32) &data_ov008_0214b0b8};
