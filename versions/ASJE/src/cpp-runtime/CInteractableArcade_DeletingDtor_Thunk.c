#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void CInteractableArcade_DeletingDtor();

/* C++ thunk: moves the pointer back 0x4C bytes (IPocketable base), then calls the deleting destructor of
 * CInteractableArcade. */
// clang-format off
asm void CInteractableArcade_DeletingDtor_Thunk(void) {
    ldr ip, =0xffffffb4
    add r0, r0, ip
    b CInteractableArcade_DeletingDtor
}
// clang-format on
