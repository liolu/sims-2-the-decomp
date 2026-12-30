/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

M2C_UNK CGoonController_GetGoonType(M2C_UNK);
void CGoonController_StartEscape(M2C_UNK);
void CGoonController_UpdatePatrol(M2C_UNK);

/* Makes the enemy patrol; after a hit, starts its escape, except robots which resume patrolling. Also counts down
 * the shot delay (+0x48). */
void CGoonController_Update(s32 self) {
    s16 shotDelay;

    if (M2C_FIELD(self, u8 *, 0x3F) != 0) {
        if ((CGoonController_GetGoonType(self) != 5) && (CGoonController_GetGoonType(self) != 1)) {
            CGoonController_StartEscape(self);
        } else {
            M2C_FIELD(self, u8 *, 0x3F) = 0U;
            M2C_FIELD(self, u8 *, 0x3E) = 0U;
        }
    } else if (M2C_FIELD(self, u8 *, 0x3E) != 0) {
        if ((CGoonController_GetGoonType(self) != 5) && (CGoonController_GetGoonType(self) != 1)) {
            CGoonController_StartEscape(self);
        } else {
            M2C_FIELD(self, u8 *, 0x3F) = 0U;
            M2C_FIELD(self, u8 *, 0x3E) = 0U;
        }
    } else {
        CGoonController_UpdatePatrol(self);
    }
    shotDelay = M2C_FIELD(self, s16 *, 0x48);
    if ((s32) shotDelay > 0) {
        M2C_FIELD(self, s16 *, 0x48) = (s16) (shotDelay - 1);
    }
}
