/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CMusicGame_Stop[];
extern u8 CMusicGame_Update[];
extern u8 CMusicGame_Start[];
extern u8 CMusicGame_DeletingDtor[];
extern u8 CMusicGame_Dtor[];

u32 CMusicGame_vtable[5] = {(u32) &CMusicGame_Dtor, (u32) &CMusicGame_DeletingDtor, (u32) &CMusicGame_Start,
                            (u32) &CMusicGame_Update, (u32) &CMusicGame_Stop};
