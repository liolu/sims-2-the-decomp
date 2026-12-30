/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef unsigned char u8;

M2C_UNK ILoadSaveMenu_Start();

/* Opens the common save menu, then makes the three slot buttons visible, even the empty ones. */
void CSaveMenu_Start(u8 *self) {
    s32 i;
    s32 *button;

    ILoadSaveMenu_Start(self);
    i = 0;
    do {
        button = ((s32 **) self)[i + 10];
        i += 1;
        button[1] |= 1;
    } while (i < 3);
}
