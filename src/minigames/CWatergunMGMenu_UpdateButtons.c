/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetFrame(s32, M2C_UNK);

/* Keeps the shoot button pressed while the jet runs (+0x35) and releases the other buttons when their 5-frame
 * counters end (+0x89 to +0x8C). */
void CWatergunMGMenu_UpdateButtons(CWatergunMGMenu *self) {
    s8 exitCount;
    s8 shootCount;
    s8 refillCount;
    s8 targetCount;
    void *temp_r2;
    void *temp_r2_2;
    void *temp_r2_3;
    void *temp_r2_4;
    void *temp_r2_5;

    if (self->isShooting != 0) {
        CActorSprite_SetFrame((s32) self->shootButton, 1);
        temp_r2                      = self->shootPressed;
        M2C_FIELD(temp_r2, s32 *, 4) = (s32) (M2C_FIELD(temp_r2, s32 *, 4) & ~1);
        self->shootTimer             = -2;
    } else if (self->shootTimer == -2) {
        self->shootTimer = 5;
    }
    exitCount = self->shootTimer;
    if ((s32) exitCount > 0) {
        self->shootTimer = (s8) (exitCount - 1);
        if (self->shootTimer == 0) {
            CActorSprite_SetFrame((s32) self->shootButton, 0);
            temp_r2_2                      = self->shootPressed;
            M2C_FIELD(temp_r2_2, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_2, s32 *, 4) | 1);
            self->shootTimer               = -1;
        }
    }
    shootCount = self->exitTimer;
    if ((s32) shootCount > 0) {
        self->exitTimer = (s8) (shootCount - 1);
        if (self->exitTimer == 0) {
            CActorSprite_SetFrame((s32) self->exitButton, 0);
            temp_r2_3                      = self->exitPressed;
            M2C_FIELD(temp_r2_3, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_3, s32 *, 4) | 1);
            self->exitTimer                = -1;
        }
    }
    refillCount = self->refillTimer;
    if ((s32) refillCount > 0) {
        self->refillTimer = (s8) (refillCount - 1);
        if (self->refillTimer == 0) {
            CActorSprite_SetFrame((s32) self->refillButton, 0);
            temp_r2_4                      = self->refillPressed;
            M2C_FIELD(temp_r2_4, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_4, s32 *, 4) | 1);
            self->refillTimer              = -1;
        }
    }
    targetCount = self->targetTimer;
    if ((s32) targetCount <= 0) {
        return;
    }
    self->targetTimer = (s8) (targetCount - 1);
    if (self->targetTimer != 0) {
        return;
    }
    CActorSprite_SetFrame((s32) self->targetButton, 0);
    temp_r2_5                      = self->targetPressed;
    M2C_FIELD(temp_r2_5, s32 *, 4) = (s32) (M2C_FIELD(temp_r2_5, s32 *, 4) | 1);
    self->targetTimer              = -1;
}
