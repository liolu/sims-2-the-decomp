/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov014_0214b258[];
extern u8 data_ov014_0214b260[];
extern u8 data_ov014_0214b268[];
extern u8 data_ov014_0214b270[];
extern u8 data_ov014_0214b278[];
extern u8 data_ov014_0214b280[];
extern u8 data_ov014_0214b288[];
extern u8 data_ov014_0214b290[];
extern u8 data_ov014_0214b298[];
extern u8 data_ov014_0214b2a0[];
extern u8 data_ov014_0214b30c[];
extern u8 CStatPanelMenu_Dtor[];
extern u8 CStatPanelMenu_DeletingDtor[];
extern u8 CStatPanelMenu_Stop[];
extern u8 CStatPanelMenu_Update[];
extern u8 CStatPanelMenu_Start[];

u32 CStatPanelMenu_vtable[5] = {(u32) &CStatPanelMenu_Dtor, (u32) &CStatPanelMenu_DeletingDtor, (u32) &CStatPanelMenu_Start,
                                (u32) &CStatPanelMenu_Update, (u32) &CStatPanelMenu_Stop};
u32 data_ov014_0214b478[12]  = {(u32) &data_ov014_0214b288,
                                (u32) &data_ov014_0214b268,
                                (u32) &data_ov014_0214b258,
                                (u32) &data_ov014_0214b278,
                                (u32) &data_ov014_0214b298,
                                (u32) &data_ov014_0214b290,
                                (u32) &data_ov014_0214b270,
                                (u32) &data_ov014_0214b260,
                                (u32) &data_ov014_0214b280,
                                (u32) &data_ov014_0214b2a0,
                                0x00000000,
                                (u32) &data_ov014_0214b30c};
