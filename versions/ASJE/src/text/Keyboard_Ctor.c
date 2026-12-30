/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);

/* Touch keyboard constructor: empty text, no key pressed (+0xBF = -1), not opened yet (+0xC4 = 0). */
void *Keyboard_Ctor(void *self) {
    M2C_FIELD(self, s8 *, 0xBC) = 0;
    M2C_FIELD(self, s8 *, 0xBF) = -1;
    M2C_FIELD(self, s8 *, 0xC4) = 0;
    Mem_Set(self + 0x76, 0, 0x36);
    return self;
}
