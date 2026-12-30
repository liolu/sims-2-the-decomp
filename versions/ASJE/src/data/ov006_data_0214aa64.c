/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CGiveGiftMenu_Dtor[];
extern u8 CGiveGiftMenu_DeletingDtor[];
extern u8 CGiveGiftMenu_Stop[];
extern u8 CGiveGiftMenu_Update[];
extern u8 CGiveGiftMenu_Start[];

u32 CGiveGiftMenu_vtable[5] = {(u32) &CGiveGiftMenu_Dtor, (u32) &CGiveGiftMenu_DeletingDtor, (u32) &CGiveGiftMenu_Start,
                               (u32) &CGiveGiftMenu_Update, (u32) &CGiveGiftMenu_Stop};
