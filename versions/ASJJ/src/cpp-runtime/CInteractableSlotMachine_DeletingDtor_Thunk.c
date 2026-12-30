#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void CInteractableSlotMachine_DeletingDtor();

/* C++ thunk: moves the pointer back 0x4C bytes (IPocketable base), then calls the deleting destructor of
 * CInteractableSlotMachine. */
// clang-format off
asm void CInteractableSlotMachine_DeletingDtor_Thunk(void) {
    ldr ip, =0xffffffb4
    add r0, r0, ip
    b CInteractableSlotMachine_DeletingDtor
}
// clang-format on
