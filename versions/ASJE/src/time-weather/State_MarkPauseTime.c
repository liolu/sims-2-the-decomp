#include "m2c.h"

/* At the start of a pause, copies the game time (+0x480C) into +0x4810 if that date is empty, to catch up the
 * elapsed time later. */
void State_MarkPauseTime(u8 *state) {
    state = state + 0x4000;
    if (*(s32 *) (state + 0x810) == (s32) 0x80000000) {
        *(s32 *) (state + 0x810) = *(s32 *) (state + 0x80C);
    }
}
