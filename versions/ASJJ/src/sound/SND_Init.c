/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK OS_InitMutex(M2C_UNK *);
M2C_UNK SND_CommandInit();
M2C_UNK SND_AlarmInit();
extern s32 data_02145e90;
extern M2C_UNK data_02145e94;

/* Sound library: initialises the sound system once (mutex, command queue and alarms). */
void SND_Init(void) {
    if (data_02145e90 != 0) {
        return;
    }
    data_02145e90 = 1;
    OS_InitMutex(&data_02145e94);
    SND_CommandInit();
    SND_AlarmInit();
}
