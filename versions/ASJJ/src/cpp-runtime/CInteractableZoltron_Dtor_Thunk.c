#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void CInteractableZoltron_Dtor();

/* C++ thunk: moves the pointer back 0x4C bytes (IPocketable base), then calls the destructor of
 * CInteractableZoltron. */
// clang-format off
asm void CInteractableZoltron_Dtor_Thunk(void) {
    ldr ip, =0xffffffb4
    add r0, r0, ip
    b CInteractableZoltron_Dtor
}
// clang-format on
