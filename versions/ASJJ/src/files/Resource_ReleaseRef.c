/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK RomBin_Unload(u16);

/* Frees the resource held in ref, then resets the ID to 0xFFFF and the pointer to 0; returns ref. */
void *Resource_ReleaseRef(void *ref) {
    RomBin_Unload(M2C_FIELD(ref, u16 *, 0));
    M2C_FIELD(ref, u16 *, 0) = 0xFFFFU;
    M2C_FIELD(ref, s32 *, 4) = 0;
    return ref;
}
