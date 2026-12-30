/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void HostList_ThrowLengthError(void);

/* Computes the new capacity of the host list to add addCount elements, with a maximum of 0x14E5E0A. */
u32 HostList_GetGrowCapacity(u32 *list, u32 addCount, u32 a2, u32 a3) {
    u32 sp0;
    u32 sp4;
    u32 *p;
    u32 r4 = list[2];
    u32 t;
    u32 x;

    if (addCount > 0x014E5E0AU - r4) {
        HostList_ThrowLengthError();
    }
    if (r4 < 0x006F74AEU) {
        x   = (r4 + 1) * 3;
        t   = x / 5;
        sp0 = t;
        p   = (t < addCount) ? &addCount : &sp0;
        return r4 + *p;
    }
    if (r4 < 0x00DEE95CU) {
        t   = (r4 + 1) >> 1;
        sp4 = t;
        p   = (t < addCount) ? &addCount : &sp4;
        return r4 + *p;
    }
    return 0x014E5E0AU;
}
