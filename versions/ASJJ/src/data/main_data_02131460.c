/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CInvalidMenu_Dtor[];
extern u8 CInvalidMenu_DeletingDtor[];
extern u8 CInvalidMenu_Start[];
extern u8 CInvalidMenu_Update[];
extern u8 CInvalidMenu_Stop[];

u32 CInvalidMenu_vtable[5] = {(u32) &CInvalidMenu_Dtor, (u32) &CInvalidMenu_DeletingDtor, (u32) &CInvalidMenu_Start,
                              (u32) &CInvalidMenu_Update, (u32) &CInvalidMenu_Stop};
