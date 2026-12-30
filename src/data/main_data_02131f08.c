#include "m2c.h"
extern u8 CCellphoneMenu_Dtor[];
extern u8 CCellphoneMenu_DeletingDtor[];
extern u8 CCellphoneMenu_Start[];
extern u8 CCellphoneMenu_Update[];
extern u8 CCellphoneMenu_Stop[];
u32 CCellphoneMenu_vtable[5] = {(u32) &CCellphoneMenu_Dtor, (u32) &CCellphoneMenu_DeletingDtor, (u32) &CCellphoneMenu_Start,
                                (u32) &CCellphoneMenu_Update, (u32) &CCellphoneMenu_Stop};
