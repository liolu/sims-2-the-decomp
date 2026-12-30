/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CSocialScreen_Dtor[];
extern u8 CSocialScreen_DeletingDtor[];
extern u8 CSocialScreen_Stop[];
extern u8 CSocialScreen_Update[];
extern u8 CSocialScreen_Start[];

u32 CSocialScreen_vtable[5] = {(u32) &CSocialScreen_Dtor, (u32) &CSocialScreen_DeletingDtor, (u32) &CSocialScreen_Start,
                               (u32) &CSocialScreen_Update, (u32) &CSocialScreen_Stop};
