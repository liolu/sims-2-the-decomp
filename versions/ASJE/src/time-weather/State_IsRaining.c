/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 v;
} W;
s32 State_IsRainForecast(void *, W);

/* Returns 1 if it is raining: first the forced setting +0x4651, then +0x4650 (2 = rain, other = none), otherwise
 * the weather computed from the game time. */
s32 State_IsRaining(GameState *state) {
    W timeArg;
    u8 weatherOverride;
    u8 weather;

    weatherOverride = state->weatherOverride;
    if (weatherOverride == 2) {
        return 1;
    }
    if (weatherOverride != 0) {
        return 0;
    }
    weather = state->weather;
    if (weather == 2) {
        return 1;
    }
    if (weather != 0) {
        return 0;
    }
    timeArg.v = state->now;
    return State_IsRainForecast(state, timeArg);
}
