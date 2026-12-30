/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_021498cc[];
extern u8 __close_console[];
extern u8 __write_console[];
extern u8 __read_console[];

u32 data_02138c10[4]  = {0x5A827999, 0x6ED9EBA1, 0x8F1BBCDC, 0xCA62C1D6};
u32 data_02138c20[19] = {0x00000000,
                         0x00000124,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         (u32) &data_021498cc,
                         0x00000100,
                         (u32) &data_021498cc,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         (u32) &__read_console,
                         (u32) &__write_console,
                         (u32) &__close_console,
                         0x00000000};
