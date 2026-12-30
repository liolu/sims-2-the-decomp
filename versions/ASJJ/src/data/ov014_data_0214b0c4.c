/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov014_0214aeb0[];
extern u8 data_ov014_0214aeb8[];
extern u8 data_ov014_0214aec0[];
extern u8 data_ov014_0214aec8[];
extern u8 data_ov014_0214aed0[];
extern u8 data_ov014_0214aed8[];
extern u8 data_ov014_0214aee0[];
extern u8 data_ov014_0214aee8[];
extern u8 data_ov014_0214aef0[];
extern u8 data_ov014_0214aef8[];
extern u8 data_ov014_0214af6c[];
extern u8 CStatPanelMenu_Dtor[];
extern u8 CStatPanelMenu_DeletingDtor[];
extern u8 CStatPanelMenu_Stop[];
extern u8 CStatPanelMenu_Update[];
extern u8 CStatPanelMenu_Start[];

u32 CStatPanelMenu_vtable[5] = {(u32) &CStatPanelMenu_Dtor, (u32) &CStatPanelMenu_DeletingDtor, (u32) &CStatPanelMenu_Start,
                                (u32) &CStatPanelMenu_Update, (u32) &CStatPanelMenu_Stop};
u32 data_ov014_0214b0d8[12]  = {(u32) &data_ov014_0214aee0,
                                (u32) &data_ov014_0214aec0,
                                (u32) &data_ov014_0214aeb0,
                                (u32) &data_ov014_0214aed0,
                                (u32) &data_ov014_0214aef0,
                                (u32) &data_ov014_0214aee8,
                                (u32) &data_ov014_0214aec8,
                                (u32) &data_ov014_0214aeb8,
                                (u32) &data_ov014_0214aed8,
                                (u32) &data_ov014_0214aef8,
                                0x00000000,
                                (u32) &data_ov014_0214af6c};
