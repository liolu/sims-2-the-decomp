#include "m2c.h"
extern u8 CCheckInMenu_Dtor[];
extern u8 CCheckInMenu_DeletingDtor[];
extern u8 CCheckInMenu_Start[];
extern u8 CCheckInMenu_Update[];
extern u8 CCheckInMenu_Stop[];
u32 CCheckInMenu_vtable[7] = {(u32) &CCheckInMenu_Dtor,
                              (u32) &CCheckInMenu_DeletingDtor,
                              (u32) &CCheckInMenu_Start,
                              (u32) &CCheckInMenu_Update,
                              (u32) &CCheckInMenu_Stop,
                              0x00000000,
                              0x00000000};
