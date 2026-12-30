/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Forces a vertical speed on the Sim (+0x28) for a few frames: +0x2AA to get onto the treadmill, -0x2AA to get
 * off. */
void CTreadmillController_Update(CTreadmillController *self) {
    volatile s32 scratch[4];
    s32 speed;
    u8 state = self->moveState;

    switch (state) {
        case 0:
            return;
        case 1:
            speed                   = 0x2AA;
            scratch[0]              = speed;
            scratch[2]              = speed;
            self->rider->velocity.y = speed;
            self->moveFrames        = (u8) (self->moveFrames - 1);
            if (self->moveFrames == 0) {
                self->moveState = 0;
            }
            return;
        case 2:
            speed                   = -0x2AA;
            scratch[1]              = speed;
            scratch[3]              = speed;
            self->rider->velocity.y = speed;
            self->moveFrames        = (u8) (self->moveFrames - 1);
            if (self->moveFrames == 0) {
                self->moveState = 0;
            }
            return;
    }
}
