#include "m2c.h"

M2C_UNK State_SetFlag(s32, u8, u8);
extern s32 gState;

/* Script command 0x14: gives value p1 to game flag p0 (State+0x4814). */
void Script_OpSetFlag(s32 context, void *params) {
    State_SetFlag(gState, M2C_FIELD(params, u8 *, 0), M2C_FIELD(params, u8 *, 1));
}
