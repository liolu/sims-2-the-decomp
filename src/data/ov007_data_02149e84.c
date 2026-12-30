#include "m2c.h"
extern u8 CLegalMenu_Dtor[];
extern u8 CLegalMenu_DeletingDtor[];
extern u8 CLegalMenu_Start[];
extern u8 CLegalMenu_Update[];
extern u8 CLegalMenu_Stop[];
u32 CLegalMenu_vtable[7] = {(u32) &CLegalMenu_Dtor,
                            (u32) &CLegalMenu_DeletingDtor,
                            (u32) &CLegalMenu_Start,
                            (u32) &CLegalMenu_Update,
                            (u32) &CLegalMenu_Stop,
                            0x00000000,
                            0x00000000};
