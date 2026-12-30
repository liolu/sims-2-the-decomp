#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void CInteractableChair_Dtor();

/* C++ thunk: moves the pointer back 0x20 bytes (IPocketable base), then calls the destructor of
 * CInteractableChair. */
// clang-format off
asm void CInteractableChair_Dtor_Thunk(void) {
    ldr ip, =0xffffffe0
    add r0, r0, ip
    b CInteractableChair_Dtor
}
// clang-format on
