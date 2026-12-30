/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u16 t;
    u8 idx;
    u8 pad;
} Tr;

typedef struct {
    u8 p0[5];
    u8 k;
    u8 p1[5];
    u8 fl;
    u8 p2[8];
    Tr tr[3];
} E;

typedef struct {
    u16 *tbl;
    s8 *s;
    u8 fl;
    u8 cnt;
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} Z;

typedef struct {
    u8 p0[0x14];
    Z *z[3];
} Q;

typedef struct {
    void *xs;
    Q *q;
} G;

extern G *gMusicModule;

void Music_ReleaseVoice(u8 i, u32 flags);

static inline E *GetE(G *g, u8 i) {
    return (E *) ((u8 *) g + 0x93c + (i << 5));
}

/* Advances by one tick an envelope of voice i (envKind: 0 volume, 1 panning, 2 pitch), with loops; cuts the voice
 * if the envelope ends at zero volume. */
void Music_TickEnvelope(u8 i, s32 envKind) {
    E *voiceState;
    Z *envelope;
    Tr *envPos;
    s32 loopStart;
    s32 loopEnd;
    s32 lastPoint;

    if (i == 0xff) {
        return;
    }
    voiceState = GetE(gMusicModule, i);
    envPos     = &voiceState->tr[envKind];
    envelope   = gMusicModule->q[voiceState->k].z[envKind];
    loopStart  = -1;
    loopEnd    = 0;
    if (!(voiceState->fl & 2)) {
        if (envelope->fl & 4) {
            loopStart = envelope->c;
            loopEnd   = envelope->d;
        } else if (envelope->fl & 2) {
            loopStart = envelope->a;
            loopEnd   = envelope->b;
        }
    } else if (envelope->fl & 2) {
        loopStart = envelope->a;
        loopEnd   = envelope->b;
    }
    if (loopStart == loopEnd && envPos->idx == loopStart) {
        envPos->idx = loopStart;
        envPos->t   = envelope->tbl[envPos->idx];
        return;
    }
    envPos->t++;
    if (envPos->t >= envelope->tbl[envPos->idx + 1]) {
        envPos->idx++;
        if (loopStart != -1) {
            if (envPos->idx >= loopEnd) {
                envPos->idx = loopStart;
                envPos->t   = envelope->tbl[envPos->idx];
            }
        } else {
            lastPoint = envelope->cnt - 1;
            if (envPos->idx >= lastPoint) {
                envPos->idx = lastPoint;
                envPos->t   = envelope->tbl[envPos->idx];
                if (envKind == 0) {
                    if (envelope->s[envPos->idx] == 0) {
                        Music_ReleaseVoice(i, 0);
                        return;
                    }
                    voiceState->fl |= 4;
                }
            }
        }
    }
}
