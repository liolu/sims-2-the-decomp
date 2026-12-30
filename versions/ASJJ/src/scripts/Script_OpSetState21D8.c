#include "game.h"
#include "m2c.h"

extern GameState *gState;

/* Script command 0x49: writes the boolean p0 to State+0x21E0; it takes part in the test for opening conversations. */
void Script_OpSetState21D8(s32 context, u8 *params) {
    s8 value;

    if (*params != 0) {
        value = 1;
    } else {
        value = 0;
    }
    gState->unk_21E0 = value;
}
