/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021319cc[];
extern u8 CSimpleScroller_Dtor[];
extern u8 CSimpleScroller_DeletingDtor[];
extern u8 CSimpleScroller_OnVBlank[];

u32 CSimpleScroller_vtable[5] = {(u32) &CSimpleScroller_Dtor, (u32) &CSimpleScroller_DeletingDtor,
                                 (u32) &CSimpleScroller_OnVBlank, 0x00000000, (u32) &data_021319cc};
