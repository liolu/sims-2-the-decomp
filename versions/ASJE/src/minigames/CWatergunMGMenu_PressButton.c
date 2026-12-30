/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetFrame(s32, M2C_UNK);

/* Shows button button pressed for 5 frames: 0 exit, 1 shoot, 2 refill, 3 target, 4 help (which follows the state
 * +0x78). */
void CWatergunMGMenu_PressButton(CWatergunMGMenu *self, u32 button) {
    void *exitSprite;
    void *shootSprite;
    void *refillSprite;
    void *targetSprite;
    void *helpOff;
    void *helpOn;

    switch (button) {
        default:
            break;
        case 0:
            CActorSprite_SetFrame((s32) self->exitButton, 1);
            exitSprite                      = self->exitPressed;
            M2C_FIELD(exitSprite, s32 *, 4) = (s32) (M2C_FIELD(exitSprite, s32 *, 4) & ~1);
            break;
        case 1:
            CActorSprite_SetFrame((s32) self->shootButton, 1);
            shootSprite                      = self->shootPressed;
            M2C_FIELD(shootSprite, s32 *, 4) = (s32) (M2C_FIELD(shootSprite, s32 *, 4) & ~1);
            break;
        case 2:
            CActorSprite_SetFrame((s32) self->refillButton, 1);
            refillSprite                      = self->refillPressed;
            M2C_FIELD(refillSprite, s32 *, 4) = (s32) (M2C_FIELD(refillSprite, s32 *, 4) & ~1);
            break;
        case 3:
            CActorSprite_SetFrame((s32) self->targetButton, 1);
            targetSprite                      = self->targetPressed;
            M2C_FIELD(targetSprite, s32 *, 4) = (s32) (M2C_FIELD(targetSprite, s32 *, 4) & ~1);
            break;
        case 4:
            if (self->helpMode == 0) {
                CActorSprite_SetFrame((s32) self->helpButton, 0);
                helpOff                      = self->helpPressed;
                M2C_FIELD(helpOff, s32 *, 4) = (s32) (M2C_FIELD(helpOff, s32 *, 4) | 1);
            } else {
                CActorSprite_SetFrame((s32) self->helpButton, 1);
                helpOn                      = self->helpPressed;
                M2C_FIELD(helpOn, s32 *, 4) = (s32) (M2C_FIELD(helpOn, s32 *, 4) & ~1);
            }
            break;
    }
    M2C_FIELD(((u8 *) self + button), s8 *, 0x89) = 5;
}
