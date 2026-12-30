/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IHBlankEffect_UpdateTable[];
extern u8 CVBlankMembraneMask_DeletingDtor[];
extern u8 CVBlankMembraneMask_Dtor[];
extern u8 CVBlankMembraneMask_OnVBlank[];

u32 CVBlankMembraneMask_vtable[4] = {(u32) &CVBlankMembraneMask_Dtor, (u32) &CVBlankMembraneMask_DeletingDtor,
                                     (u32) &CVBlankMembraneMask_OnVBlank, (u32) &IHBlankEffect_UpdateTable};
