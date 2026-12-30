/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 RomBin_LoadUnpacked(u16);

/* Stores in ref the resource ID resourceId (u16 at +0) and the pointer to the loaded data at +4; used when a scene
 * is created. */
void Resource_AcquireRef(void *ref, u16 resourceId) {
    M2C_FIELD(ref, u16 *, 0) = resourceId;
    M2C_FIELD(ref, s32 *, 4) = RomBin_LoadUnpacked(M2C_FIELD(ref, u16 *, 0));
}
