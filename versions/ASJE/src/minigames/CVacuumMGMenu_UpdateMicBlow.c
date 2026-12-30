/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8x4;

void Bg_LoadFileWithControl(U16One, u16, s32, s32, s32, s32, s32, U16Pair, U8x4, s32);
void Bg_ClearLayer(s32);
void Bg_SetControlHidden(s32, U16One);
extern u8 data_ov017_0214c36c[];

/* Measures the mic noise over 8000 samples; from 0x44AA20 up, a blow clears the dust veil with a 5-background
 * animation (0x2133 to 0x2137). */
void CVacuumMGMenu_UpdateMicBlow(CVacuumMGMenu *self) {
    U16Pair pr1;
    U8x4 q1;
    U16Pair pr2;
    U8x4 q2;
    U16Pair pr3;
    U8x4 q3;
    U16Pair pr4;
    U8x4 q4;
    U16Pair pr5;
    U8x4 q5;
    s32 energy;
    s32 diff;
    u32 sampleIndex;
    s8 *nextSample;
    s8 *samples;
    s32 prevIndex;
    u8 *sprite;
    u8 *qq;
    u16 *hh;

    samples     = (s8 *) self->micBuffer;
    energy      = 0;
    nextSample  = samples + 1;
    sampleIndex = 1;
    do {
        prevIndex = sampleIndex - 1;
        diff      = *nextSample - samples[prevIndex];
        sampleIndex += 1;
        energy += diff * diff;
        nextSample += 1;
    } while (sampleIndex < 0x1F40);
    if (energy >= 0x44AA20) {
        self->blowDetected = 1;
    }
    if (self->blowDetected != 0 && self->hasDustVeil != 0) {
        if (self->blowAnimFrame == 0) {
            self->blowAnimFrame = self->blowAnimFrame + 1;
        }
    }
    if (self->blowAnimFrame == 0) {
        return;
    }
    switch (self->blowAnimFrame) {
        case 1:
            sprite                = self->dustIconSprite;
            *(u32 *) (sprite + 4) = *(u32 *) (sprite + 4) & ~1;
            qq                    = (u8 *) &q1;
            qq[0]                 = 0;
            qq[1]                 = 0;
            qq[2]                 = 0;
            qq[3]                 = 0;
            hh                    = (u16 *) &pr1;
            hh[0]                 = 0;
            hh[1]                 = 0;
            Bg_LoadFileWithControl(*(U16One *) (data_ov017_0214c36c + self->blowBgBuffer * 2), 0x2133, 1, 0, 0x10, 0x10, 0,
                                   pr1, q1, 1);
            break;
        case 2:
            qq    = (u8 *) &q2;
            qq[0] = 0;
            qq[1] = 0;
            qq[2] = 0;
            qq[3] = 0;
            hh    = (u16 *) &pr2;
            hh[0] = 0;
            hh[1] = 0;
            Bg_LoadFileWithControl(*(U16One *) (data_ov017_0214c36c + self->blowBgBuffer * 2), 0x2134, 1, 0, 0x10, 0x10, 0,
                                   pr2, q2, 1);
            break;
        case 3:
            qq    = (u8 *) &q3;
            qq[0] = 0;
            qq[1] = 0;
            qq[2] = 0;
            qq[3] = 0;
            hh    = (u16 *) &pr3;
            hh[0] = 0;
            hh[1] = 0;
            Bg_LoadFileWithControl(*(U16One *) (data_ov017_0214c36c + self->blowBgBuffer * 2), 0x2135, 1, 0, 0x10, 0x10, 0,
                                   pr3, q3, 1);
            break;
        case 4:
            qq    = (u8 *) &q4;
            qq[0] = 0;
            qq[1] = 0;
            qq[2] = 0;
            qq[3] = 0;
            hh    = (u16 *) &pr4;
            hh[0] = 0;
            hh[1] = 0;
            Bg_LoadFileWithControl(*(U16One *) (data_ov017_0214c36c + self->blowBgBuffer * 2), 0x2136, 1, 0, 0x10, 0x10, 0,
                                   pr4, q4, 1);
            break;
        case 5:
            qq    = (u8 *) &q5;
            qq[0] = 0;
            qq[1] = 0;
            qq[2] = 0;
            qq[3] = 0;
            hh    = (u16 *) &pr5;
            hh[0] = 0;
            hh[1] = 0;
            Bg_LoadFileWithControl(*(U16One *) (data_ov017_0214c36c + self->blowBgBuffer * 2), 0x2137, 1, 0, 0x10, 0x10, 0,
                                   pr5, q5, 1);
            break;
        case 6:
            Bg_ClearLayer(0);
            self->blowAnimFrame = 0;
            self->hasDustVeil   = 0;
            break;
        default:
            break;
    }
    if (self->hasDustVeil == 0) {
        return;
    }
    Bg_SetControlHidden(0, *(U16One *) (data_ov017_0214c36c + self->blowBgBuffer * 2));
    self->blowBgBuffer  = (self->blowBgBuffer == 0);
    self->blowAnimFrame = self->blowAnimFrame + 1;
}
