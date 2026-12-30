/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 a, b, c, d;
} V4;
typedef struct {
    s32 x, y, z;
} V3;

void Time_GetDate(V4 *, V3 *);
void Time_GetClock(V3 *, V3 *);

/* Returns 1 if the weather is rainy at time when: a draw fixed by the date, three periods per day, 0x26 chances in
 * 256. Also used by the forecast (0x937, 0x938). */
s32 State_IsRainForecast(s32 dummy, V3 when) {
    V4 sp0;
    V3 clock;
    V4 sp1c;
    V3 sp2c;
    s32 seed;
    u32 startHour;
    s32 salt;
    s32 roll;

    Time_GetDate(&sp1c, &when);
    sp0 = sp1c;
    Time_GetClock(&sp2c, &when);
    clock     = sp2c;
    seed      = sp0.a * 0x6F + (sp0.c * 0x29 + sp0.b * 3);
    startHour = ((u32) (seed * 0xD)) & 7;
    if ((u32) clock.x >= startHour + 0x10 || (u32) clock.x < startHour) {
        salt = 0xB7;
    } else if ((u32) clock.x >= ((((u32) (seed * 0x29)) & 7) + 8)) {
        salt = 0xD3;
    } else {
        salt = 0x3B;
    }
    roll = (u8) ((((salt + seed) * 0x10DCD + 0x11B5D) * 0x10DCD) + 0x35E2);
    if (roll < 0x26) {
        return 1;
    }
    return 0;
}
