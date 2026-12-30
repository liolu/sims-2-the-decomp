/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gBgLayers[];
void __cxa_vec_ctor(void *, s32, s32, void (*)(void), s32);
void Bg_StateCtor(void);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021123c8(void) {
    __cxa_vec_ctor(gBgLayers, 2, 0x1D8, Bg_StateCtor, 0);
}
