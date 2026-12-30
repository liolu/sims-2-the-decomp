/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Player_SetCameraRelativeMove(s32, M2C_UNK);

/* Message 0x13 locks the controls; 1 and 7 set or invert the movement mode; 0x1D links the menu indicator (+0x30);
 * 0x12 puts the vacuum away. */
s32 CVacuumController_OnMessage(CVacuumController *self, s32 message, u8 *data) {
    M2C_UNK relative;

    switch (message) {                                 /* irregular */
        case 7:
            if (self->moveMode == 0) {
                relative = 1;
            } else {
                relative = 0;
            }
            Player_SetCameraRelativeMove((s32) self->actor, relative);
            return 0;
        case 19:
            self->inputLocked = (u8) *data;
            return 0;
        case 1:
            self->moveMode = (u8) *data;
            return 0;
        case 29:
            self->menuFlags = data;
            return 0;
        case 18:
            self->finished = 1;
            return 0;
        default:
            return 0;
    }
}
