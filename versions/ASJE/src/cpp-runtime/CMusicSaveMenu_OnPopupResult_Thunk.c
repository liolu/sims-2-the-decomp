#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void CMusicSaveMenu_OnPopupResult();

/* Pointer adapter: moves back 0x24 bytes to the full object, then calls CMusicSaveMenu_OnPopupResult. */
// clang-format off
asm void CMusicSaveMenu_OnPopupResult_Thunk(void) {
    ldr ip, =0xffffffdc
    add r0, r0, ip
    b CMusicSaveMenu_OnPopupResult
}
// clang-format on
