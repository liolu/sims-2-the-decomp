/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov008_0214af84[];
extern u8 CLoadMenu_Dtor[];
extern u8 CLoadMenu_DeletingDtor[];
extern u8 CLoadMenu_StartCardAccess[];
extern u8 CLoadMenu_OnSlotSelected[];
extern u8 ILoadSaveMenu_OnDone[];
extern u8 ILoadSaveMenu_Stop[];
extern u8 ILoadSaveMenu_Update[];
extern u8 ILoadSaveMenu_Start[];
extern u8 ILoadSaveMenu_StartCardAccess_Thunk[];

u32 data_ov008_0214b010[3] = {(u32) &ILoadSaveMenu_StartCardAccess_Thunk, 0x00000000, (u32) &data_ov008_0214af84};
u32 CLoadMenu_vtable[10]   = {(u32) &CLoadMenu_Dtor,       (u32) &CLoadMenu_DeletingDtor,    (u32) &ILoadSaveMenu_Start,
                              (u32) &ILoadSaveMenu_Update, (u32) &ILoadSaveMenu_Stop,        (u32) &CLoadMenu_OnSlotSelected,
                              (u32) &ILoadSaveMenu_OnDone, (u32) &CLoadMenu_StartCardAccess, 0xFFFFFFDC,
                              (u32) &data_ov008_0214af84};
