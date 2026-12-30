/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 WMi_CheckInitialized();

/* Library function: returns the bitmap of allowed wireless channels. */
u16 WM_GetAllowedChannel(void) {
    if (WMi_CheckInitialized() != 0) {
        return 0x8000U;
    }
    return *(u16 *) 0x027FFCFA;
}
