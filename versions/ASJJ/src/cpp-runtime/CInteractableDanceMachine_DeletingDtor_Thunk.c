#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void CInteractableDanceMachine_DeletingDtor();

/* C++ thunk: moves the pointer back 0x4C bytes (IPocketable base), then calls the deleting destructor of
 * CInteractableDanceMachine. */
// clang-format off
asm void CInteractableDanceMachine_DeletingDtor_Thunk(void) {
    ldr ip, =0xffffffb4
    add r0, r0, ip
    b CInteractableDanceMachine_DeletingDtor
}
// clang-format on
