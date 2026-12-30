/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void DC_InvalidateRange(M2C_UNK, M2C_UNK);

extern s32 gSndSharedWork;

/* Returns the number of the last sound command finished by the ARM7, read from the shared area gSndSharedWork
 * after invalidating the cache. */
s32 SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange(gSndSharedWork, 0x280);
    return *(M2C_UNK *) gSndSharedWork;
}
