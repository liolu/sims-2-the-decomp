/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02134f78[];
extern u8 CMusicSaveMenu_Dtor[];
extern u8 CMusicSaveMenu_DeletingDtor[];
extern u8 CMusicSaveMenu_OnPopupResult[];
extern u8 CMusicSaveMenu_Stop[];
extern u8 CMusicSaveMenu_Update[];
extern u8 CMusicSaveMenu_Start[];

u32 CMusicSaveMenu_vtable[8] = {(u32) &CMusicSaveMenu_Dtor,
                                (u32) &CMusicSaveMenu_DeletingDtor,
                                (u32) &CMusicSaveMenu_Start,
                                (u32) &CMusicSaveMenu_Update,
                                (u32) &CMusicSaveMenu_Stop,
                                (u32) &CMusicSaveMenu_OnPopupResult,
                                0xFFFFFFDC,
                                (u32) &data_02134f78};
