#include "m2c.h"
extern u8 __mbtowc_noconv[];
extern u8 __wctomb_noconv[];
u32 data_02138e54[2] = {(u32) &__mbtowc_noconv, (u32) &__wctomb_noconv};
