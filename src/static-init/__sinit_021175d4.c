/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK __cxa_vec_ctor(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *, s32);
extern s32 data_027e14a4;
extern s32 gCollisionStack;
extern M2C_UNK data_027e14ac;
extern M2C_UNK Array_EmptyElementCtor;

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: sets up the collision globals (gCollisionStack = 0x2000) and constructs an array of 40
 * elements of 0x3C bytes. */
__declspec(INIT) void __sinit_021175d4(void) {
    gCollisionStack = 0x2000;
    data_027e14a4   = 8;
    __cxa_vec_ctor(&data_027e14ac, 0x28, 0x3C, &Array_EmptyElementCtor, 0);
}
