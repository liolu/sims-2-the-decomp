#include "m2c.h"
extern M2C_UNK gState;

/* Tells whether the pocket item can be used: furniture (+0xD) needs an editable room (State+0x44E0 not -1), else
 * returns the flag at +0xC. */
s32 IPocketable_CanUseFromPocket(u8 *self) {
    if (self[0xD] != 0) {
        return *(s32 *) ((u8 *) *(u8 **) &gState + 0x4000 + 0x4e0) != -1 ? 1 : 0;
    }
    return self[0xC];
}
