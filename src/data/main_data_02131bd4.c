/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_02131b3c[];
extern u8 COptionPageCredits_Dtor[];
extern u8 COptionPageCredits_DeletingDtor[];
extern u8 COptionPageCredits_Update[];
extern u8 COptionPageCredits_Close[];
extern u8 COptionPageCredits_Open[];

u32 COptionPageCredits_vtable[7] = {(u32) &COptionPageCredits_Dtor,
                                    (u32) &COptionPageCredits_DeletingDtor,
                                    (u32) &COptionPageCredits_Open,
                                    (u32) &COptionPageCredits_Close,
                                    (u32) &COptionPageCredits_Update,
                                    0x00000000,
                                    (u32) &data_02131b3c};
