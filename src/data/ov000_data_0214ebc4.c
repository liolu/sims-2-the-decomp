#include "m2c.h"
extern u8 CAlienAutopsy_Dtor[];
extern u8 CAlienAutopsy_DeletingDtor[];
extern u8 CAlienAutopsy_Start[];
extern u8 CAlienAutopsy_Update[];
extern u8 CAlienAutopsy_Stop[];
u32 CAlienAutopsy_vtable[5] = {(u32) &CAlienAutopsy_Dtor, (u32) &CAlienAutopsy_DeletingDtor, (u32) &CAlienAutopsy_Start,
                               (u32) &CAlienAutopsy_Update, (u32) &CAlienAutopsy_Stop};
