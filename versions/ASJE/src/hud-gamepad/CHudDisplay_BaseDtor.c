/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Bg_FillMapRect(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
extern M2C_UNK CHudDisplay_vtable;

/* Destructor of the game HUD: clears the two bottom rows of layer 2 (tile rows 0x16 and 0x17). */
M2C_UNK **CHudDisplay_BaseDtor(M2C_UNK **self) {
    *self = &CHudDisplay_vtable;
    Bg_FillMapRect(2, 0, 0x16, 0x20, 2, 0x30);
    return self;
}
