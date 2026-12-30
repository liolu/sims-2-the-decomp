/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021333d4[];
extern u8 CSpamMenu_Dtor[];
extern u8 CSpamMenu_DeletingDtor[];
extern u8 CSpamMenu_Stop[];
extern u8 CSpamMenu_Update[];
extern u8 CSpamMenu_Start[];

u32 CSpamMenu_vtable[7] = {(u32) &CSpamMenu_Dtor,   (u32) &CSpamMenu_DeletingDtor, (u32) &CSpamMenu_Start,
                           (u32) &CSpamMenu_Update, (u32) &CSpamMenu_Stop,         0x00000000,
                           (u32) &data_021333d4};
