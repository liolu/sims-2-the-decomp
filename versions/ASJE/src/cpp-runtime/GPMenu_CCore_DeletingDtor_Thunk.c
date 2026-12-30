#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void GPMenu_CCore_DeletingDtor();

/* Compiler adapter: brings the pointer from the VBlank base (+0x24) back to the menu then calls
 * GPMenu_CCore_DeletingDtor. */
// clang-format off
asm void GPMenu_CCore_DeletingDtor_Thunk(void) {
    ldr ip, =0xffffffdc
    add r0, r0, ip
    b GPMenu_CCore_DeletingDtor
}
// clang-format on
