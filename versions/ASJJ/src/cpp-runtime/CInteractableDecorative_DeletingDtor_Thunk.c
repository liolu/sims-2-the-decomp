#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void CInteractableDecorative_DeletingDtor();

/* C++ thunk: moves the pointer back 0x4C bytes (IPocketable base), then calls the deleting destructor of
 * CInteractableDecorative. */
// clang-format off
asm void CInteractableDecorative_DeletingDtor_Thunk(void) {
    ldr ip, =0xffffffb4
    add r0, r0, ip
    b CInteractableDecorative_DeletingDtor
}
// clang-format on
