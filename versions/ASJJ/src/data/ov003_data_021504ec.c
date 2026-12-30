/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 CCreateASimMenu_DeletingDtor[];
extern u8 CCreateASimMenu_Close[];
extern u8 CCreateASimMenu_Dtor[];

u32 CCreateASimMenu_vtable[4] = {(u32) &CCreateASimMenu_Dtor, (u32) &CCreateASimMenu_DeletingDtor,
                                 (u32) &CCreateASimMenu_Close, 0x00000000};
