/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gPaintings[];
void __cxa_vec_ctor(void *, s32, s32, void (*)(void), s32);
void Painting_CtorEmpty(void);

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: constructs gPaintings, an array of 6 paintings of 0x302 bytes. */
__declspec(INIT) void __sinit_021173e8(void) {
    __cxa_vec_ctor(gPaintings, 6, 0x302, Painting_CtorEmpty, 0);
}
