#include "m2c.h"
extern u8 CStatPanelMenu_Dtor[];
extern u8 CStatPanelMenu_DeletingDtor[];
extern u8 CStatPanelMenu_Start[];
extern u8 CStatPanelMenu_Update[];
extern u8 CStatPanelMenu_Stop[];
u32 CStatPanelMenu_vtable[5] = {(u32) &CStatPanelMenu_Dtor, (u32) &CStatPanelMenu_DeletingDtor, (u32) &CStatPanelMenu_Start,
                                (u32) &CStatPanelMenu_Update, (u32) &CStatPanelMenu_Stop};
