/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Time_ReadRtcAsync(s32, M2C_UNK *);
extern M2C_UNK State_OnClockRead;

/* Starts a non-blocking read of the console clock into State+0x47F0; the conversion to seconds happens when the
 * read ends. */
void State_RequestClock(s32 state) {
    Time_ReadRtcAsync(state + 0x47F0, &State_OnClockRead);
}
