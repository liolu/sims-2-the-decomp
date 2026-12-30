/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CWatergunController_ToggleLockOn();
M2C_UNK CControllerManager_KillChildren();
M2C_UNK CAnimationControllerParams_Ctor();
M2C_UNK Actor_PushController();
M2C_UNK ControllerParams_Dtor();
M2C_UNK Player_SetCameraRelativeMove();

typedef struct {
    s32 x, y, z;
} V3;
typedef struct {
    u8 p[0x30];
    u16 h;
    u8 q[3];
    u8 c;
    u8 r[6];
} O;

/* Message 0x13 locks the controls; 0x15 locks on or releases stopVel target; 0x16 refills the gun (animation
 * 0x43); 7 and 1 set the movement mode; 0x1C links the menu. */
u32 CWatergunController_OnMessage(CWatergunController *self, s32 message, u8 *data) {
    volatile V3 velCopy;
    O animParams;
    volatile V3 stopVel;
    V3 *velPtr;
    s32 tmp;

    switch (message) {
        case 0x13:
            self->inputLocked = *data;
            return 0;
        case 0x15:
            return CWatergunController_ToggleLockOn(self, data);
        case 0x16:
            CControllerManager_KillChildren(((u8 *) self->actor) + 0xe0, self);
            CAnimationControllerParams_Ctor(&animParams);
            animParams.h = 0x43;
            animParams.c = 0;
            Actor_PushController((u32) self->actor, 3, &animParams, self);
            stopVel.x = 0;
            stopVel.y = 0;
            stopVel.z = 0;
            velPtr    = (V3 *) &self->actor->velocity.x;
            velCopy.x = 0;
            velPtr->x = 0;
            tmp       = stopVel.y;
            velCopy.y = tmp;
            velPtr->y = tmp;
            tmp       = stopVel.z;
            velCopy.z = tmp;
            velPtr->z = tmp;
            ControllerParams_Dtor(&animParams);
            return 0;
        case 7:
            Player_SetCameraRelativeMove((u32) self->actor, self->moveMode == 0);
            return 0;
        case 1:
            self->moveMode = *data;
            return 0;
        case 0x1c:
            self->menuShared = data;
            return 0;
    }
    return 0;
}
