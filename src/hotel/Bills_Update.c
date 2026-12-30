/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 a, b, c, wd;
} Dt;
typedef struct {
    s32 t;
    Dt d;
    u32 hr;
    s32 pad[3];
} Fr;

extern GameState *gState;
extern s32 State_GetFlag(void *, s32);
extern void Bills_RepossessObject(void *);
extern s32 Bills_ComputeAmount(void *);
extern void Time_GetClock(u32 *, s32 *);
extern void Time_GetDate(Dt *, s32 *);
extern s32 FX_ModS32(s32, s32);

/* Adds a bill every Saturday at 11:00, 2 at most; beyond that, seizes one piece of furniture per week. Active only
 * with flag 0x13. */
void Bills_Update(s32 *bills) {
    Fr frame;
    s32 weekday;
    s32 lim;
    s32 *p;
    u16 *ph;
    s32 *pc;
    s32 big;
    s32 now;
    if (State_GetFlag(gState, 0x13) == 0) {
        return;
    }
    if (bills[3] == -1) {
        bills[0] = gState->now;
        bills[3] = 0;
    }
    frame.t = gState->now;
    Time_GetDate(&frame.d, &frame.t);
    weekday = frame.d.wd;
    if (weekday == 6) {
        Time_GetClock(&frame.hr, &frame.t);
        if (frame.hr < 11) {
            frame.t -= 0x93a80;
        }
    }
    while (weekday != 6) {
        frame.t -= 0x15180;
        weekday -= 1;
        if (weekday < 0) {
            weekday = 6;
        }
    }
    if (frame.t < 0) {
        frame.t -= FX_ModS32(frame.t + 0x80000000, 0x15180);
    } else {
        frame.t -= FX_ModS32(frame.t, 0x15180);
    }
    frame.t += 0x9ab0;
    while (frame.t > bills[0] && bills[3] < 2) {
        *(u16 *) (bills + 2) += Bills_ComputeAmount(bills);
        bills[0] += 0x93a80;
        bills[3]++;
    }
    if (frame.t <= bills[0]) {
        return;
    }
    if (bills[1] + 0x93a80 > gState->now) {
        return;
    }
    Bills_RepossessObject(bills);
}
