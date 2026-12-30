#include "m2c.h"
extern u8 data_02149a0c[];
extern u8 __read_console[];
extern u8 __write_console[];
extern u8 __close_console[];
u32 data_02138d60[19] = {0x00000000,
                         0x00000124,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         (u32) &data_02149a0c,
                         0x00000100,
                         (u32) &data_02149a0c,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         0x00000000,
                         (u32) &__read_console,
                         (u32) &__write_console,
                         (u32) &__close_console,
                         0x00000000};
