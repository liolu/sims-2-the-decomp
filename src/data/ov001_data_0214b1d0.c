#include "m2c.h"
extern u8 CBuildMenu_Dtor[];
extern u8 CBuildMenu_DeletingDtor[];
extern u8 CBuildMenu_Start[];
extern u8 CBuildMenu_Update[];
extern u8 CBuildMenu_Stop[];
u32 CBuildMenu_vtable[7] = {(u32) &CBuildMenu_Dtor,
                            (u32) &CBuildMenu_DeletingDtor,
                            (u32) &CBuildMenu_Start,
                            (u32) &CBuildMenu_Update,
                            (u32) &CBuildMenu_Stop,
                            0x00000000,
                            0x00000000};
