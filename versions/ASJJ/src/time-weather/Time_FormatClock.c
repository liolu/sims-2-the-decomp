/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Time_FormatText(void *, u8, u8, u8, s32, s32);

/* Writes into out the time of clock clock (hour at +0x10) using textId template textId. */
void Time_FormatClock(void *clock, s32 out, s32 textId) {
    Time_FormatText(clock, (u8) M2C_FIELD(clock, s32 *, 0x10), (u8) M2C_FIELD(clock, s32 *, 0x14),
                    (u8) M2C_FIELD(clock, s32 *, 0x18), out, textId);
}
