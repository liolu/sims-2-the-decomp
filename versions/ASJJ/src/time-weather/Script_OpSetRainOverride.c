#include "game.h"
#include "m2c.h"

M2C_UNK CScene_UpdateNightNodes(s32);
extern GameState *gState;
extern GameWorld *gWorld;

/* Script command 0x43: forces the rain by writing p0 to State+0x4658 (0 = normal computation, 2 = rain, other =
 * dry) and refreshes the room lighting. */
void Script_OpSetRainOverride(s32 context, u8 *params) {
    gState->weather = (u8) *params;
    CScene_UpdateNightNodes((s32) gWorld->scene);
}
