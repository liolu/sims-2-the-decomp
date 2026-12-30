#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void CInteractableTV_Dtor();

/* C++ thunk: moves the pointer back 0x4C bytes (IPocketable base), then calls the destructor of CInteractableTV. */
// clang-format off
asm void CInteractableTV_Dtor_Thunk(void) {
    ldr ip, =0xffffffb4
    add r0, r0, ip
    b CInteractableTV_Dtor
}
// clang-format on
