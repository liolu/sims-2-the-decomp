/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Bg_FillMapRect(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
extern M2C_UNK CNPCMoodMeter_vtable;

/* Clears the two top rows of layer 2 and restores the gauge vtable; called when leaving a conversation. */
M2C_UNK **CNPCMoodMeter_BaseDtor(M2C_UNK **self) {
    *self = &CNPCMoodMeter_vtable;
    Bg_FillMapRect(2, 0, 0, 0x20, 2, 0x30);
    return self;
}
