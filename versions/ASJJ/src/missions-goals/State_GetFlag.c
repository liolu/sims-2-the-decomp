/* compiler: 1.2/sp2p3  */
#include "m2c.h"

/* Returns 1 if story flag flagId (0 to 0x57) is set in the bits at State+0x481C, otherwise 0; state = State. */
s32 State_GetFlag(s32 state, s32 flagId) {
    s32 isSet;

    isSet = 1;
    if (!((1 << (flagId & 0x1F)) & M2C_FIELD((state + ((flagId >> 5) * 4)), s32 *, 0x481c))) {
        isSet = 0;
    }
    return isSet;
}
