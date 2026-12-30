/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Player_SetCameraRelativeMove(s32, M2C_UNK);

/* 0x13: locks the controls (+0x34); 1: sets the movement mode (+0x35); 7: applies the opposite of that mode. */
s32 CMetalDetectorController_OnMessage(CMetalDetectorController *self, s32 message, u8 *value) {
    M2C_UNK relative;

    switch (message) {                                 /* irregular */
        case 19:
            self->locked = (u8) *value;
            return 0;
        case 1:
            self->moveMode = (u8) *value;
            return 0;
        case 7:
            if (self->moveMode == 0) {
                relative = 1;
            } else {
                relative = 0;
            }
            Player_SetCameraRelativeMove((s32) self->actor, relative);
            return 0;
        default:
            return 0;
    }
}
