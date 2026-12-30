/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_ov008_0214afc0[];
extern u8 ILoadSaveMenu_Dtor[];
extern u8 ILoadSaveMenu_DeletingDtor[];
extern u8 ILoadSaveMenu_StartCardAccess[];
extern u8 ILoadSaveMenu_OnDone[];
extern u8 ILoadSaveMenu_Stop[];
extern u8 ILoadSaveMenu_Update[];
extern u8 ILoadSaveMenu_Start[];

u32 ILoadSaveMenu_vtable[10] = {(u32) &ILoadSaveMenu_Dtor,
                                (u32) &ILoadSaveMenu_DeletingDtor,
                                (u32) &ILoadSaveMenu_Start,
                                (u32) &ILoadSaveMenu_Update,
                                (u32) &ILoadSaveMenu_Stop,
                                0x00000000,
                                (u32) &ILoadSaveMenu_OnDone,
                                (u32) &ILoadSaveMenu_StartCardAccess,
                                0xFFFFFFDC,
                                (u32) &data_ov008_0214afc0};
