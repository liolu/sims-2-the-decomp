/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Ick_Add(s32, M2C_UNK, M2C_UNK);
extern s32 gState;

/* Call from a flirty guest (text 0x8EC): broken plumbing; adds 3 puddles (Ick Pile, State+0x45E4) to each of rooms
 * 29, 18, 20, 15 and 8. */
void GuestEvent_BrokenPlumbingFlirty(void) {
    Ick_Add(gState + 0x45E4, 0x1D, 3);
    Ick_Add(gState + 0x45E4, 0x12, 3);
    Ick_Add(gState + 0x45E4, 0x14, 3);
    Ick_Add(gState + 0x45E4, 0xF, 3);
    Ick_Add(gState + 0x45E4, 8, 3);
}
