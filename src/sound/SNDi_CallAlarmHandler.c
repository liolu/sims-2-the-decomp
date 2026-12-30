/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

extern M2C_UNK data_02147e60;

/* Sound library: calls the handler of the alarm in the low byte of message if the id in the next byte is still
 * current. */
void SNDi_CallAlarmHandler(s32 message) {
    M2C_UNK (*temp_r1)(s32);
    s32 alarm;

    alarm = ((u8) message * 0xC) + (s32) &data_02147e60;
    if ((u8) (message >> 8) != M2C_FIELD(alarm, u8 *, 8)) {
        return;
    }
    temp_r1 = M2C_FIELD(alarm, M2C_UNK(**)(s32), 0);
    if (temp_r1 == NULL) {
        return;
    }
    temp_r1(M2C_FIELD(alarm, s32 *, 4));
}
