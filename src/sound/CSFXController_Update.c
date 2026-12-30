/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CScene_PlayMusic(s32);
M2C_UNK Music_PlayJingle(u16);
M2C_UNK Music_Play(u16);
M2C_UNK Sound_Stop(s32);
s32 Sound_PlayAt(u16, void *);
s32 Sound_Play();
extern u8 data_02139408;
extern GameWorld *gWorld;

/* Plays a sound (with a position if given), a music, a jingle, or the room music (0x2B); when both music and sound
 * are absent, stops the stored sound. */
void CSFXController_Update(CSFXController *self) {
    u16 soundId;
    s32 *handlePtr;
    s32 handle;
    s32 hasPosition;
    volatile s32 tmp[2];
    s32 a;
    s32 b;

    soundId = self->soundId;
    if (soundId == 0x2A0 && self->musicId == 0x2A) {
        handlePtr = (s32 *) self->handlePtr;
        if (handlePtr != NULL) {
            Sound_Stop(*handlePtr);
        }
    } else if (soundId == 0x2A0) {
        if (self->musicId == 0x2B) {
            CScene_PlayMusic((s32) gWorld->scene);
        } else {
            Music_Play(self->musicId);
        }
    } else if (self->isJingle != 0) {
        Music_PlayJingle(soundId);
    } else {
        if (self->posX != *(s32 *) &data_02139408 || (a = *((s32 *) &data_02139408 + 1), tmp[0] = a, self->posY != a) ||
            (b = *((s32 *) &data_02139408 + 2), tmp[1] = b, self->posZ != b)) {
            hasPosition = 1;
        } else {
            hasPosition = 0;
        }
        if (hasPosition != 0) {
            handle = Sound_PlayAt(soundId, (u8 *) &self->posX);
        } else {
            handle = Sound_Play();
        }
        handlePtr = (s32 *) self->handlePtr;
        if (handlePtr != NULL) {
            *handlePtr = handle;
        }
    }
    self->finished = 1;
}
