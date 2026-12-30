/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Npc_SetGiftRequest(s32, u8, u8, u8);
extern GameState *gState;

/* Script command 0x41: records for NPC p0 the expected item p1 and the value p2 (two slots, State+0x3028). */
void Script_OpSetNpcGiftRequest(s32 context, void *params) {
    Npc_SetGiftRequest(((s32) gState) + 0x2FA4, M2C_FIELD(params, u8 *, 0), M2C_FIELD(params, u8 *, 1),
                       M2C_FIELD(params, u8 *, 2));
}
