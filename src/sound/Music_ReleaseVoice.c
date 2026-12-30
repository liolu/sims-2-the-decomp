/* compiler: 1.2/sp2 -thumb */
#include "m2c.h"

typedef struct {
    u8 p0[5];
    u8 k;
    u8 p1[3];
    u8 x;
    u8 a;
    u8 fl;
    u8 p2[5];
    u8 m : 2;
    u8 rest : 6;
    u16 t;
    u8 p3[0xc];
} E;

typedef struct {
    u8 p0[8];
    u8 slot;
    u8 p1[0x1b];
} Y;

typedef struct {
    u32 f0;
    u8 p4;
    u8 b5;
    u8 p6[2];
    u32 f8;
    u32 fc;
    u32 f10;
    u8 p14[0x10];
} X;

typedef struct {
    u8 p0[8];
    u8 b8;
} Z;

typedef struct {
    u8 p0[0x14];
    Z *z;
    u8 p18[8];
} Q;

typedef struct {
    X *xs;
    Q *q;
    u8 p8[0x34];
    Y ys[1];
} G;

typedef struct {
    u32 v[6];
} C;

extern G *gMusicModule;
extern C gSoftwareVoices[];
extern C data_02142558[];
extern C data_0214255c[];
extern u8 data_02142e7c[];

void SoundMixer_CutVoice(u8 i);

static inline E *GetE(G *g, u8 i) {
    return (E *) ((u8 *) g + 0x93c + (i << 5));
}

/* Ends voice i according to flags: 0 cut, 1 continue without fade, 2 release, 3 fade out; bit 0x10 keeps the link
 * with the channel. */
void Music_ReleaseVoice(u8 i, u32 flags) {
    u8 keepLink;
    E *voiceState;
    C *softVoice;
    X *sample;
    Z *instrument;

    keepLink = (flags & 0x10) ? 1 : 0;
    if (i == 0xff) {
        return;
    }
    voiceState = GetE(gMusicModule, i);
    softVoice  = &gSoftwareVoices[i];
    if (softVoice->v[0] != 0 && (u8) (flags & ~0x10) != 0) {
        sample = &gMusicModule->xs[voiceState->x];
        if (sample->b5 & 0x10) {
            data_02142558[i].v[0] = sample->f0 + sample->f10;
            data_0214255c[i].v[0] = sample->f10 - sample->fc;
        } else {
            data_02142558[i].v[0] = sample->f0 + sample->f8;
            data_0214255c[i].v[0] = 0;
        }
        if (softVoice->v[0] >= data_02142558[i].v[0]) {
            SoundMixer_CutVoice(i);
            if (voiceState->a != 0xff) {
                if (i == gMusicModule->ys[voiceState->a].slot) {
                    gMusicModule->ys[voiceState->a].slot = 0xff;
                }
            }
            voiceState->a    = 0xff;
            data_02142e7c[i] = 3;
            return;
        }
    }
    if (voiceState->a != 0xff) {
        if (i == gMusicModule->ys[voiceState->a].slot && keepLink == 0) {
            gMusicModule->ys[voiceState->a].slot = 0xff;
        }
    }
    flags &= ~0x10;
    switch ((u8) flags) {
        case 0:
            SoundMixer_CutVoice(i);
            voiceState->a    = 0xff;
            voiceState->fl   = 0;
            voiceState->m    = 0;
            data_02142e7c[i] = 3;
            return;
        case 1:
            voiceState->fl |= 2;
            return;
        case 2:
            voiceState->fl |= 2;
            instrument = gMusicModule->q[voiceState->k].z;
            if (instrument == 0 || (instrument->b8 & 2) || !(voiceState->fl & 8)) {
                voiceState->fl |= 4;
            }
            return;
        case 3:
            voiceState->fl |= 6;
            return;
    }
}
