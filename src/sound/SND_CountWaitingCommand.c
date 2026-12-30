/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 SND_CountReservedCommand();
s32 SND_CountFreeCommand();

/* Sound library: returns the number of commands sent and still waiting to be processed. */
s32 SND_CountWaitingCommand(void) {
    s32 freeCount;

    freeCount = SND_CountFreeCommand();
    return (0x100 - freeCount) - SND_CountReservedCommand();
}
