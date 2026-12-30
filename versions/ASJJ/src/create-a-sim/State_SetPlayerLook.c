/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 w[9];
} Blk9;

/* Copies the player Sim look look (0x26 bytes) to the game state at +0x47AC and sets bit 1 of the state flags (Sim
 * created). */
void State_SetPlayerLook(u8 *state, u8 *look) {
    *(Blk9 *) ((GameState *) state)->playerLook = *(Blk9 *) look;
    ((GameState *) state)->playerModel          = *(u16 *) (look + 0x24);
    *(s32 *) state                              = *(s32 *) state | 1;
}
