/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK FX_Init();
M2C_UNK OS_InitThread();
M2C_UNK OS_Init();
M2C_UNK OS_InitTick();

/* Called by the entry point before main: initialises the console operating system, the threads and the time
 * counter. */
void NitroStartUp(void) {
    OS_Init();
    OS_InitThread();
    OS_InitTick();
    FX_Init();
}
