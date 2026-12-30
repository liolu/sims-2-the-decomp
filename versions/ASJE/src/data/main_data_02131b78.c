/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IOptionPage_Update[];
extern u8 COptionPageSFX_Dtor[];
extern u8 COptionPageSFX_DeletingDtor[];
extern u8 COptionPageSFX_Open[];
extern u8 COptionPageSFX_Close[];

u32 COptionPageSFX_vtable[5] = {(u32) &COptionPageSFX_Dtor, (u32) &COptionPageSFX_DeletingDtor, (u32) &COptionPageSFX_Open,
                                (u32) &COptionPageSFX_Close, (u32) &IOptionPage_Update};
