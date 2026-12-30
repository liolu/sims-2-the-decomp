/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CPirateCards_Stop[];
extern u8 CPirateCards_Update[];
extern u8 CPirateCards_Start[];
extern u8 CPirateCards_DeletingDtor[];
extern u8 CPirateCards_Dtor[];

u32 CPirateCards_vtable[5] = {(u32) &CPirateCards_Dtor, (u32) &CPirateCards_DeletingDtor, (u32) &CPirateCards_Start,
                              (u32) &CPirateCards_Update, (u32) &CPirateCards_Stop};
