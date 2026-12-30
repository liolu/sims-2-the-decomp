/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u16 data_ov005_0214a984[];
void CActorSprite_PlayAnimScript(void *, u16, s32);

/* Changes the pressed state (+0x8D) of the simple button and plays the matching sprite animation, only if the
 * state differs. */
void CPushButton_SetPressed(void *self, s32 pressed) {
    u8 *bytes = (u8 *) self;
    if ((s32) bytes[0x8D] == pressed) {
        return;
    }
    bytes[0x8D] = (u8) pressed;
    CActorSprite_PlayAnimScript(self, data_ov005_0214a984[bytes[0x8D] != 0], 0);
    ((CPushButton *) bytes)->flags |= 16;
}
