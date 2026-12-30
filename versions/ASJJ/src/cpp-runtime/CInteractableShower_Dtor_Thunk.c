#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void CInteractableShower_Dtor();

/* C++ thunk: moves the pointer back 0x4C bytes (IPocketable base), then calls the destructor of
 * CInteractableShower. */
// clang-format off
asm void CInteractableShower_Dtor_Thunk(void) {
    ldr ip, =0xffffffb4
    add r0, r0, ip
    b CInteractableShower_Dtor
}
// clang-format on
