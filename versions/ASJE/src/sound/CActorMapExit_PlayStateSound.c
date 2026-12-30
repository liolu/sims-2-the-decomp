/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
M2C_UNK Sound_PlayAt(s32, void *);

/* Plays the opening or closing sound matching the door state (+0x211). */
void CActorMapExit_PlayStateSound(CActorMapExit *self) {
    s32 soundId;
    u16 doorId;
    doorId  = self->id;
    soundId = 0xCE;
    if (doorId == 5) {
        if (self->doorState == 1) {
            soundId = 0xD2;
        }
    } else if (doorId == 6) {
        if (self->doorState == 1) {
            soundId = 0xD3;
        } else {
            soundId = 0xE2;
        }
    } else if (doorId == 0x17) {
        if (self->doorState == 1) {
            soundId = 0x268;
        } else {
            soundId = 0xE2;
        }
    } else if (doorId == 0x1D) {
        if (self->doorState == 1) {
            soundId = 0xCB;
        } else {
            soundId = 0xE2;
        }
    } else if (doorId == 0x16) {
        if (self->doorState == 1) {
            soundId = 0x4D;
        } else {
            soundId = 0x2A0;
        }
    }
    if (soundId >= 0x2A0) {
        return;
    }
    Sound_PlayAt(soundId, (u8 *) &self->pos.x);
}
