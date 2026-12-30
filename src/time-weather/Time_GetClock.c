/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} Hms;

s32 FX_ModS32(s32, s32);

/* Converts a time in seconds (seconds) into hour, minute and second, written as three words to out. */
void Time_GetClock(Hms *out, s32 *seconds) {
    Hms clock;
    s32 v;
    s32 daySeconds;
    s32 rest;

    v = *seconds;
    if (v < 0) {
        daySeconds = FX_ModS32(v + 0x80000000, 0x15180);
    } else {
        daySeconds = FX_ModS32(v + 0x2D7F, 0x15180);
    }
    rest    = FX_ModS32(daySeconds, 0xE10);
    clock.a = daySeconds / 0xE10;
    clock.b = rest / 0x3C;
    clock.c = FX_ModS32(rest, 0x3C);
    *out    = clock;
}
