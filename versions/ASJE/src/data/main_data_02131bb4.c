/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 IOptionPage_Update[];
extern u8 COptionPageMusic_Dtor[];
extern u8 COptionPageMusic_DeletingDtor[];
extern u8 COptionPageMusic_Open[];
extern u8 COptionPageMusic_Close[];

u32 COptionPageMusic_vtable[5] = {(u32) &COptionPageMusic_Dtor, (u32) &COptionPageMusic_DeletingDtor,
                                  (u32) &COptionPageMusic_Open, (u32) &COptionPageMusic_Close, (u32) &IOptionPage_Update};
