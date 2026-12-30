/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov008_0214abf0[];
extern u8 CWirelessLoadMenu_Dtor[];
extern u8 CWirelessLoadMenu_DeletingDtor[];
extern u8 CWirelessLoadMenu_OnSlotSelected[];
extern u8 ILoadSaveMenu_StartCardAccess[];
extern u8 ILoadSaveMenu_OnDone[];
extern u8 ILoadSaveMenu_Stop[];
extern u8 ILoadSaveMenu_Update[];
extern u8 ILoadSaveMenu_Start[];
extern u8 CLoadMenu_StartCardAccess_Thunk[];

u32 data_ov008_0214aca4[3]       = {(u32) &CLoadMenu_StartCardAccess_Thunk, 0x00000000, (u32) &data_ov008_0214abf0};
u32 CWirelessLoadMenu_vtable[10] = {(u32) &CWirelessLoadMenu_Dtor,
                                    (u32) &CWirelessLoadMenu_DeletingDtor,
                                    (u32) &ILoadSaveMenu_Start,
                                    (u32) &ILoadSaveMenu_Update,
                                    (u32) &ILoadSaveMenu_Stop,
                                    (u32) &CWirelessLoadMenu_OnSlotSelected,
                                    (u32) &ILoadSaveMenu_OnDone,
                                    (u32) &ILoadSaveMenu_StartCardAccess,
                                    0xFFFFFFDC,
                                    (u32) &data_ov008_0214abf0};
