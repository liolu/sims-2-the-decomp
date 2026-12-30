/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[16];
} T32;

void Music_SetSlotTempo(s32 a, u8 b);

/* Starts playback (bit 0x10 of +0xA52); nonzero fromStart = restarts from the beginning with the original settings
 * and the first pattern. */
void CMusicGame_StartPlayback(CMusicGame *self, s32 fromStart) {
    u8 *songPlayer;

    if (fromStart != 0) {
        self->mixerRecordPos             = self->mixerRecordStart;
        *(s32 *) (((u8 *) self) + 0x958) = *(s32 *) (((u8 *) self) + 0x954);
        if (self->mixerRecordLength != 0) {
            self->keyboardState            = self->unk_90E;
            self->trackMask                = self->savedTrackMask;
            *(P2 *) ((u8 *) self + 0x8E3)  = *(P2 *) ((u8 *) self + 0x911);
            self->unk_8E5                  = self->unk_913;
            self->octaveShift              = self->unk_914;
            self->instrumentType           = self->unk_915;
            self->currentVoice             = self->unk_916;
            self->unk_8E9                  = self->unk_917;
            self->filterSlider1            = self->unk_918;
            self->filterSlider2            = self->unk_919;
            self->tempo                    = self->unk_91A;
            self->patternIndex             = self->unk_91B;
            *(T32 *) ((u8 *) self + 0x8EE) = *(T32 *) ((u8 *) self + 0x91C);
            Music_SetSlotTempo(0, self->tempo);
        }
        if (self->gameMode == 1) {
            songPlayer                   = self->player;
            *(s32 *) (songPlayer + 0x14) = *(s32 *) (self->patterns + 0x10);
        } else {
            songPlayer                   = self->player;
            *(s32 *) (songPlayer + 0x14) = ((s32 *) self->patterns)[self->patternIndex << 1];
        }
        songPlayer                   = *(u8 *volatile *) ((u8 *) &self->player);
        self->keyboardState          = (u16) (**(u8 **) (songPlayer + 0x14) + 1);
        songPlayer                   = *(u8 *volatile *) ((u8 *) &self->player);
        *(u16 *) (songPlayer + 0x22) = 0x100;
        songPlayer                   = *(u8 *volatile *) ((u8 *) &self->player);
        *(u8 **) (songPlayer + 0x14) = *(u8 **) (songPlayer + 0x14) + 1;
        self->mixerFlags             = self->mixerFlags | 0x40;
    }
    self->mixerFlags = self->mixerFlags | 0x10;
}
