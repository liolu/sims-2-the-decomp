/* compiler: 2.0/sp1p5 */
#include "m2c.h"

extern u8 data_0214980c[];
extern u8 __close_console[];
extern u8 __write_console[];
extern u8 __read_console[];

u32 data_02138df8[19] = {0x00000002,
                         0x00000108,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         (u32) &data_0214980c,
                         0x00000100,
                         (u32) &data_0214980c,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         (u32) &__read_console,
                         (u32) &__write_console,
                         (u32) &__close_console,
                         0x00000000};
