#include "m2c.h"
extern u8 CUnderConstructionMenu_Dtor[];
extern u8 CUnderConstructionMenu_DeletingDtor[];
extern u8 CUnderConstructionMenu_Start[];
extern u8 CUnderConstructionMenu_Update[];
extern u8 CUnderConstructionMenu_Stop[];
u32 CUnderConstructionMenu_vtable[5] = {(u32) &CUnderConstructionMenu_Dtor, (u32) &CUnderConstructionMenu_DeletingDtor,
                                        (u32) &CUnderConstructionMenu_Start, (u32) &CUnderConstructionMenu_Update,
                                        (u32) &CUnderConstructionMenu_Stop};
