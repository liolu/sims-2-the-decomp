/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CCreditsMenu_Dtor[];
extern u8 CCreditsMenu_DeletingDtor[];
extern u8 CCreditsMenu_Stop[];
extern u8 CCreditsMenu_Update[];
extern u8 CCreditsMenu_Start[];

u32 CCreditsMenu_vtable[5] = {(u32) &CCreditsMenu_Dtor, (u32) &CCreditsMenu_DeletingDtor, (u32) &CCreditsMenu_Start,
                              (u32) &CCreditsMenu_Update, (u32) &CCreditsMenu_Stop};
