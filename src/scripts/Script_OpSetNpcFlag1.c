/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

extern GameState *gState;

/* Script command 0x3C: sets mask 1 of the field +0x14 of the record of NPC p0 (table State+0x21DC). */
void Script_OpSetNpcFlag1(s32 context, u8 *params) {
    s32 record;

    record                         = (*params * 0x2C) + (((s32) gState) + 0x21DC);
    M2C_FIELD(record, s32 *, 0x14) = (s32) (M2C_FIELD(record, s32 *, 0x14) | 1);
}
