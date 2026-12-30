/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gState;
extern void MusicGame_ReadInput(u8 *a, u8 *b);
extern void SoundMixer_Mix(void);
extern void CMusicGame_UpdateInterface(u8 *a);
extern void Music_FreeFinishedSlots(void);
extern void SoundVoice_ReleaseFinished(void);

/* Music mixer main loop: reads stylus and buttons, updates the screen and pays State+0x63 + 5 simoleons each time
 * counter State+0x480C changes. */
void CMusicGame_Update(u8 *self) {
    CMusicGame *game;
    u8 *state;
    s32 timeTick;
    u8 *p;
    s32 payment;
    s32 ip;
    s32 v;

    ((u8 *) game) = self;
    if ((game->mixerFlags & 0x20) == 0) {
        game->mixerFlags |= 1;
    }
    MusicGame_ReadInput(((u8 *) game), ((u8 *) game) + 0x8d2);
    if ((game->mixerFlags & 0x20) == 0) {
        if (game->requestFlags & 1) {
            game->mixerFlags &= ~8;
            game->mixerFlags = game->mixerFlags | 0x20;
            if ((game->mixerFlags & 8) == 0) {
                do {
                    SoundMixer_Mix();
                } while ((game->mixerFlags & 8) == 0);
            }
            game->mixerFlags   = game->mixerFlags & ~0x20;
            game->requestFlags = game->requestFlags & ~1;
        }
        game->mixerFlags = game->mixerFlags & ~1;
    }

    state    = *(u8 **) &gState;
    timeTick = *(s32 *) (state + 0x480c);
    if (timeTick != game->lastTimeTick) {
        payment                           = state[0x63] + 5;
        *(s32 *) (state + 0x2000 + 0xf68) = *(s32 *) (state + 0x2000 + 0xf68) + payment;
        p                                 = state + 0x2f68;
        ip                                = *(s32 *) (state + 0x2000 + 0xf68);
        if (ip > 0xf423f) {
            *(s32 *) p = 0xf423f;
        } else if (ip < 0) {
            *(s32 *) p = 0;
        }
        if (payment > 0) {
            p[0xc]             = 1;
            *(s32 *) (p + 0x4) = *(s32 *) (p + 0x4) + payment;
            if (*(s32 *) (p + 0x4) > 0xf423f || *(s32 *) (p + 0x4) < 0) {
                *(s32 *) (p + 0x4) = 0xf423f;
            }
        } else {
            *(s32 *) (p + 0x8) = *(s32 *) (p + 0x8) - payment;
            if (*(s32 *) (p + 0x8) > 0xf423f || *(s32 *) (p + 0x8) < 0) {
                *(s32 *) (p + 0x8) = 0xf423f;
            }
        }
        game->lastTimeTick = (u8) timeTick;
    }
    CMusicGame_UpdateInterface(((u8 *) game));
    if ((game->mixerFlags & 0x20) == 0) {
        game->mixerFlags |= 1;
    }
    Music_FreeFinishedSlots();
    SoundVoice_ReleaseFinished();
    if ((game->mixerFlags & 0x20) != 0) {
        return;
    }
    if (game->requestFlags & 1) {
        game->mixerFlags &= ~8;
        game->mixerFlags = game->mixerFlags | 0x20;
        if ((game->mixerFlags & 8) == 0) {
            do {
                SoundMixer_Mix();
            } while ((game->mixerFlags & 8) == 0);
        }
        game->mixerFlags   = game->mixerFlags & ~0x20;
        game->requestFlags = game->requestFlags & ~1;
    }
    game->mixerFlags = game->mixerFlags & ~1;
}
