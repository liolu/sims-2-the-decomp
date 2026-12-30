/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK DC_InvalidateRange(void *, M2C_UNK);
extern void *gSndSharedWork;

/* Sound library: returns the channel status bits from the shared work. */
u16 SND_GetChannelStatus(void) {
    DC_InvalidateRange(gSndSharedWork, 0x280);
    return M2C_FIELD(gSndSharedWork, u16 *, 8);
}
