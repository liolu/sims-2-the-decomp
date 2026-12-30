/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK CMenu_Ctor(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
extern M2C_UNK MD_Controller_vtable;

/* Constructor of menu 4, the metal detector: sets the energy drain per frame while running (0x40, +0x30) and the
 * cost of a retrieval (0x30000, +0x34). */
void *MD_Controller_Ctor(void *self) {
    CMenu_Ctor(self, 4, 0, 0, 0);
    M2C_FIELD(self, M2C_UNK **, 0) = &MD_Controller_vtable;
    M2C_FIELD(self, s32 *, 0x24)   = 0;
    M2C_FIELD(self, s32 *, 0x28)   = 0x2000;
    M2C_FIELD(self, s32 *, 0x2C)   = 0x40;
    M2C_FIELD(self, s32 *, 0x30)   = 0x40;
    M2C_FIELD(self, s32 *, 0x34)   = 0x30000;
    M2C_FIELD(self, s32 *, 0x38)   = 0;
    M2C_FIELD(self, s32 *, 0x58)   = 0;
    M2C_FIELD(self, s32 *, 0x64)   = 0;
    M2C_FIELD(self, s32 *, 0xA4)   = 0;
    M2C_FIELD(self, s32 *, 0xA8)   = 0;
    M2C_FIELD(self, s32 *, 0xAC)   = 0;
    M2C_FIELD(self, s32 *, 0xB0)   = 0;
    return self;
}
