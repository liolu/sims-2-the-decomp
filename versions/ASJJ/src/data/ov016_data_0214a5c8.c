/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CTitleSceenMenu_Dtor[];
extern u8 CTitleSceenMenu_DeletingDtor[];
extern u8 CTitleSceenMenu_Stop[];
extern u8 CTitleSceenMenu_Update[];
extern u8 CTitleSceenMenu_Start[];

u32 CTitleSceenMenu_vtable[6] = {(u32) &CTitleSceenMenu_Dtor,  (u32) &CTitleSceenMenu_DeletingDtor,
                                 (u32) &CTitleSceenMenu_Start, (u32) &CTitleSceenMenu_Update,
                                 (u32) &CTitleSceenMenu_Stop,  0x00000000};
