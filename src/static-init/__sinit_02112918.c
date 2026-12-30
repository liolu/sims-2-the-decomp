/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gPaletteAnims[];
extern u8 data_02139c30[];
void __cxa_vec_ctor(void *, s32, s32, void (*)(void), void (*)(void));
void __register_global_object(void *, void *, void *);
void Palette_AnimationListCtor(void);
void Palette_AnimationListDtor(void);
void Palette_AnimationListsDtor(void);

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: builds gPaletteAnims, an array of 2 palette animation lists of 0x34 bytes, and registers
 * their destructor. */
__declspec(INIT) void __sinit_02112918(void) {
    __cxa_vec_ctor(gPaletteAnims, 2, 0x34, Palette_AnimationListCtor, Palette_AnimationListDtor);
    __register_global_object(NULL, Palette_AnimationListsDtor, data_02139c30);
}
