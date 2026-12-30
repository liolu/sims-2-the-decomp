/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Shows (visible non-zero) or hides sprite self through bit 0 of its flags +4. */
void GPMenu_SetSpriteVisible(void *self, s32 visible) {
    if (visible != 0) {
        M2C_FIELD(self, s32 *, 4) = (s32) (M2C_FIELD(self, s32 *, 4) | 1);
        return;
    }
    M2C_FIELD(self, s32 *, 4) = (s32) (M2C_FIELD(self, s32 *, 4) & ~1);
}
