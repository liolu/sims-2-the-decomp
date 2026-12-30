/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 v;
} W;
void Weather_SetOverride(u8 *, u8, W);
extern GameState *gState;

/* Starts the sky transition to type +0x2C (State +0x4648), then finishes at once or, if +0x30, when it reaches
 * 1.0. */
void CWeatherController_Update(CWeatherController *self) {
    volatile s32 fr[2];
    u8 *weatherState;
    enum {
        KK = 0x1000
    } k;

    weatherState = (u8 *) gState + 0x4648;
    if ((u8) self->started == 0) {
        Weather_SetOverride(weatherState, (u8) * (s32 *) &self->targetType, *(W *) &self->speed);
        self->started = 1;
    } else {
        k     = KK;
        fr[0] = k;
        fr[1] = k;
        if (*(s32 *) weatherState >= k) {
            self->finished = 1;
        }
    }
    if (self->waitForEnd == 0) {
        self->finished = 1;
    }
}
