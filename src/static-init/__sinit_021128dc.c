/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gBgLayers[];
void __cxa_vec_ctor(void *, s32, s32, void (*)(void), s32);
void Bg_StateCtor(void);

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: builds gBgLayers, an array of 2 objects of 0x1D8 bytes, with constructor Bg_StateCtor. */
__declspec(INIT) void __sinit_021128dc(void) {
    __cxa_vec_ctor(gBgLayers, 2, 0x1D8, Bg_StateCtor, 0);
}
