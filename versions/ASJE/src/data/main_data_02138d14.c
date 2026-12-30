/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 __wctomb_noconv[];
extern u8 __mbtowc_noconv[];

u32 data_02138d14[2] = {(u32) &__mbtowc_noconv, (u32) &__wctomb_noconv};
