/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 GX_ResetBankForOBJExtPltt();
extern s32 data_02145f48;
extern s32 data_02145f4c;

/* Library function: opens the sprite extended palette VRAM for loading. */
void GX_BeginLoadOBJExtPltt(void) {
    s32 temp_r0;

    temp_r0       = GX_ResetBankForOBJExtPltt();
    data_02145f4c = temp_r0;
    switch (temp_r0) {                              /* irregular */
        case 0x0:
            return;
        case 0x40:
            data_02145f48 = 0x06894000;
            return;
        case 0x20:
            data_02145f48 = 0x06890000;
            return;
    }
}
