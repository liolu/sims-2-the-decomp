#include "m2c.h"

/* Sets (value nonzero) or clears story flag flagId in the bits at State+0x4814; state = State. Saved over 11
 * bytes. */
void State_SetFlag(s32 state, s32 flagId, s32 value) {
    s32 bit;
    s32 shift;
    u8 *wordPtr;
    if (value != 0) {
        bit = 1;
    } else {
        bit = 0;
    }
    shift                             = flagId & 0x1F;
    wordPtr                           = state + ((flagId >> 5) * 4);
    M2C_FIELD(wordPtr, s32 *, 0x4814) = (s32) ((~(1 << shift) & M2C_FIELD(wordPtr, s32 *, 0x4814)) | (bit << shift));
}
