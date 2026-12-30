#include "game.h"
#include "m2c.h"

extern GameState *gState;

/* Script command 0x35: resets the script counter at State+0x2F9B to zero. */
void Script_OpResetCounter(void) {
    gState->scriptCounter = 0;
}
