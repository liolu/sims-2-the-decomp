/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gPaletteAnims[];
extern u8 data_02139af0[];
void __cxa_vec_ctor(void *, s32, s32, void (*)(void), void (*)(void));
void __register_global_object(void *, void *, void *);
void Palette_AnimationListCtor(void);
void Palette_AnimationListDtor(void);
void Palette_AnimationListsDtor(void);

#pragma define_section INIT ".init" \
                            ".init"

__declspec(INIT) void __sinit_021127dc(void) {
    __cxa_vec_ctor(gPaletteAnims, 2, 0x34, Palette_AnimationListCtor, Palette_AnimationListDtor);
    __register_global_object(NULL, Palette_AnimationListsDtor, data_02139af0);
}
