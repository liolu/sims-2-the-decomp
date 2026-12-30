#include "m2c.h"
extern u8 CNoteMenu_Stop[];
extern u8 CNoteMenu_Update[];
extern u8 CNoteMenu_Start[];
extern u8 CNoteMenu_DeletingDtor[];
extern u8 CNoteMenu_Dtor[];
u32 CNoteMenu_vtable[8] = {(u32) &CNoteMenu_Dtor,
                           (u32) &CNoteMenu_DeletingDtor,
                           (u32) &CNoteMenu_Start,
                           (u32) &CNoteMenu_Update,
                           (u32) &CNoteMenu_Stop,
                           0x00000000,
                           0x00000000,
                           0x00000000};
