#include "m2c.h"

/* Uses instructions the compiler never generates: written in assembly. */
extern void CTradingGame_OnPopupResult();

/* C++ thunk: moves the pointer back 0x24 bytes and calls CTradingGame_OnPopupResult from the second virtual table. */
// clang-format off
asm void CTradingGame_OnPopupResult_Thunk(void) {
    ldr ip, =0xffffffdc
    add r0, r0, ip
    b CTradingGame_OnPopupResult
}
// clang-format on
