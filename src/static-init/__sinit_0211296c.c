/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk02139e90 {
    u8 unk0;
    u8 unk1;
    u8 buffer[8];
} Unk02139e90;

extern Unk02139e90 gPadState;
extern Unk02139e90 *gPad;
void Mem_Set(void *, s32, u32);

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: clears the 8 bytes of button state in gPadState and sets the gPad pointer. */
__declspec(INIT) void __sinit_0211296c(void) {
    gPadState.unk0 = 0;
    gPad           = &gPadState;
    Mem_Set(gPadState.buffer, 0, 8);
}
