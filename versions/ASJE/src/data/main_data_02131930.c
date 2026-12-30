/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CBGDisplayMenu_Dtor[];
extern u8 CBGDisplayMenu_DeletingDtor[];
extern u8 CBGDisplayMenu_Stop[];
extern u8 CBGDisplayMenu_Update[];
extern u8 CBGDisplayMenu_Start[];

u32 CBGDisplayMenu_vtable[5] = {(u32) &CBGDisplayMenu_Dtor, (u32) &CBGDisplayMenu_DeletingDtor, (u32) &CBGDisplayMenu_Start,
                                (u32) &CBGDisplayMenu_Update, (u32) &CBGDisplayMenu_Stop};
