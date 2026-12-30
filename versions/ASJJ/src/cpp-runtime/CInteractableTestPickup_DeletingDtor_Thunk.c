#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void CInteractableTestPickup_DeletingDtor();

/* C++ thunk: moves the pointer back 0x20 bytes (IPocketable base), then calls the deleting destructor of
 * CInteractableTestPickup. */
// clang-format off
asm void CInteractableTestPickup_DeletingDtor_Thunk(void) {
    ldr ip, =0xffffffe0
    add r0, r0, ip
    b CInteractableTestPickup_DeletingDtor
}
// clang-format on
