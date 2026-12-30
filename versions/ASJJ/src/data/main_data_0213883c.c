/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0214952c[];
extern u8 __close_console[];
extern u8 __write_console[];
extern u8 __read_console[];

u32 data_0213883c[4]  = {0x5A827999, 0x6ED9EBA1, 0x8F1BBCDC, 0xCA62C1D6};
u32 data_0213884c[19] = {0x00000000,
                         0x00000124,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         (u32) &data_0214952c,
                         0x00000100,
                         (u32) &data_0214952c,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         (u32) &__read_console,
                         (u32) &__write_console,
                         (u32) &__close_console,
                         0x00000000};
