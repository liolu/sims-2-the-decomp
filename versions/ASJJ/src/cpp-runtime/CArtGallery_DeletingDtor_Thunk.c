#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void CArtGallery_DeletingDtor();

/* Pointer adapter: moves back 0x24 bytes, from the IVBlankProcess part to the object, then calls
 * CArtGallery_DeletingDtor. */
// clang-format off
asm void CArtGallery_DeletingDtor_Thunk(void) {
    ldr ip, =0xffffffdc
    add r0, r0, ip
    b CArtGallery_DeletingDtor
}
// clang-format on
