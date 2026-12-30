/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void OS_Init(void);
void OS_InitThread(void);
void OS_InitTick(void);
void FX_Init(void);

/* Called by the entry point before main: initialises the console operating system, the threads and the time
 * counter. */
void NitroStartUp(void) {
    OS_Init();
    OS_InitThread();
    OS_InitTick();
    FX_Init();
}
