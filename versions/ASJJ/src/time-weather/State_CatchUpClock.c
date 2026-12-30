/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 year;
    s32 month;
    s32 day;
    s32 week;
} Date;

typedef struct {
    s32 hour;
    s32 minute;
    s32 second;
} Time;

extern GameState *gState;
extern s32 data_021283b8[];
void Time_ReadDateTime(void *);
void Npc_SimulateAbsence(void *, void *, void *);
typedef struct {
    u32 v;
} W32;
void Hotel_CatchUpTimers(void *, W32, W32);

static inline s32 DateToDays(s32 year, s32 month, s32 day) {
    s32 y    = year - 2000;
    s32 days = y * 365 + (y >> 2) + day + data_021283b8[(u32) (month - 1)];
    s32 adj;
    if ((y & 3) != 0 || month > 2) {
        adj = 1;
    } else {
        adj = 0;
    }
    return days + adj;
}

static inline s32 Conv(Date *date, Time *time) {
    s32 days = DateToDays(date->year + 2000, date->month, date->day);
    return (days - 1) * 86400 + 0x80000000 + (time->minute * 60 + time->hour * 3600 + time->second);
}

/* Reads the console clock again into State+0x47F8 and +0x480C (seconds), then catches up the time elapsed since
 * +0x4810 for NPCs, dirt and building works. */
void State_CatchUpClock(GameState *state) {
    Time_ReadDateTime(state->date);
    state->now = Conv((Date *) gState->date, (Time *) gState->time);
    Npc_SimulateAbsence(state->npcs, (u8 *) &state->pauseTime, (u8 *) &state->now);
    Hotel_CatchUpTimers(state->hotel, *(W32 *) &state->pauseTime, *(W32 *) &state->now);
}
