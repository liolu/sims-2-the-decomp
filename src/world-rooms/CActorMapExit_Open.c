/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
void CActorMapExit_PlayOpenSound(u8 *, s32);
void Actor_PlayAnim(void *, s32, s32, s32, s32);

/* Starts opening the door: state 3 at +0x211, opening animation and sound, timer reset to 0x1E. */
void CActorMapExit_Open(CActorMapExit *self) {
    s32 state = self->doorState;
    if (state == 0) {
        CActorMapExit_PlayOpenSound(((u8 *) self), state);
        Actor_PlayAnim(self, 0x87, 0, 1, 0);
        self->doorState = 3;
        return;
    }
    if (state == 1) {
        self->animStatus &= ~8;
        self->doorState = 3;
        return;
    }
    if (state == 2) {
        self->closeTimer = 0x1E;
    }
}
