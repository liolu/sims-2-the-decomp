/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK PushCommand_impl(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
s32 SNDi_SetAlarmHandler(M2C_UNK, M2C_UNK, s32);

/* Sound library: queues command 0x12 to set up sound alarm alarmNo and registers its handler handler with argument
 * handlerArg. */
void SND_SetupAlarm(M2C_UNK alarmNo, M2C_UNK tick, M2C_UNK period, M2C_UNK handler, s32 handlerArg) {
    PushCommand_impl(0x12, alarmNo, tick, period, SNDi_SetAlarmHandler(alarmNo, handler, handlerArg));
}
