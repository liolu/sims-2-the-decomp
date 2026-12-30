/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 _dfix();
M2C_UNK _dmul(M2C_UNK, s32, M2C_UNK, M2C_UNK);

/* Converts a double floating point number to Fx32 (multiplies by 4096) and stores it in dest. */
void Fx_FromDouble(s32 *dest, M2C_UNK arg1, M2C_UNK arg2) {
    _dmul(0, 0x40B00000, arg1, arg2);
    *dest = _dfix();
}
