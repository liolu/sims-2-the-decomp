/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CMap_Dtor[];
extern u8 CMap_DeletingDtor[];
extern u8 CMap_Stop[];
extern u8 CMap_Update[];
extern u8 CMap_Start[];

u32 CMap_vtable[5] = {(u32) &CMap_Dtor, (u32) &CMap_DeletingDtor, (u32) &CMap_Start, (u32) &CMap_Update, (u32) &CMap_Stop};
