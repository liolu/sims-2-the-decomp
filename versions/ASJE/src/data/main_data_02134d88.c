/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CCrimeMGMenu_Dtor[];
extern u8 CCrimeMGMenu_DeletingDtor[];
extern u8 CCrimeMGMenu_Stop[];
extern u8 CCrimeMGMenu_Update[];
extern u8 CCrimeMGMenu_Start[];

u32 CCrimeMGMenu_vtable[5] = {(u32) &CCrimeMGMenu_Dtor, (u32) &CCrimeMGMenu_DeletingDtor, (u32) &CCrimeMGMenu_Start,
                              (u32) &CCrimeMGMenu_Update, (u32) &CCrimeMGMenu_Stop};
