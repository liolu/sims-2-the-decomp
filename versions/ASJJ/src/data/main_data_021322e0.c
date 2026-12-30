/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CInteractObjectMenu_Dtor[];
extern u8 CInteractObjectMenu_DeletingDtor[];
extern u8 CInteractObjectMenu_Stop[];
extern u8 CInteractObjectMenu_Update[];
extern u8 CInteractObjectMenu_Start[];

u32 CInteractObjectMenu_vtable[5] = {(u32) &CInteractObjectMenu_Dtor, (u32) &CInteractObjectMenu_DeletingDtor,
                                     (u32) &CInteractObjectMenu_Start, (u32) &CInteractObjectMenu_Update,
                                     (u32) &CInteractObjectMenu_Stop};
