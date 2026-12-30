#include "game.h"
#include "m2c.h"

extern GameState *gState;

/* Script command 0x33: adds one to the script counter at State+0x2F9B. */
void Script_OpIncrementCounter(void) {
    gState->scriptCounter = (u8) (gState->scriptCounter + 1);
}
