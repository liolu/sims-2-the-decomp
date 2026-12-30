/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK OS_InitMutex(M2C_UNK *);
M2C_UNK SND_CommandInit();
M2C_UNK SND_AlarmInit();

/* Sound library: initialises the sound system once (mutex, command queue and alarms). */
void SND_Init(void) {
    if (data_02146370 != 0) {
        return;
    }
    data_02146370 = 1;
    OS_InitMutex(&data_02146374);
    SND_CommandInit();
    SND_AlarmInit();
}
