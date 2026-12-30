#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void CArtGallery_Dtor();

/* Pointer adapter: moves back 0x24 bytes, from the IVBlankProcess part to the object, then calls CArtGallery_Dtor. */
// clang-format off
asm void CArtGallery_Dtor_Thunk(void) {
    ldr ip, =0xffffffdc
    add r0, r0, ip
    b CArtGallery_Dtor
}
// clang-format on
