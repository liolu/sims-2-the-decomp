/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u8 p0[6];
    u8 f6;
    u8 f7;
    u8 p8[9];
    u8 m : 2;
    u8 n : 2;
    u8 rest : 4;
    u8 p12[0xe];
} E;

typedef struct {
    u8 p0[0x14];
    s32 f14;
    u8 p18[0xc];
} X;

typedef struct {
    u8 p0[0xc];
    u8 *fc;
    u8 *f10;
    u8 p14[0xc];
} Q;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 p3[2];
    u8 f5;
    u8 p6;
    u8 f7;
    u8 slot;
    u8 p9[3];
    s32 fc;
    s8 f10;
    u8 f11;
    u8 p12[2];
    s8 f14;
    u8 p15[0xd];
    u8 f22;
    u8 p23;
} C;

typedef struct {
    X *xs;
    Q *q;
    u8 p8[0x34];
    C ch[0x40];
    E es[1];
} G;

extern G *gMusicModule;
extern u8 data_0212769c[];
extern s32 *data_02136698;

static inline E *GetE(G *g, u8 i) {
    return (E *) ((u8 *) g + 0x93c + (i << 5));
}

/* Applies the volume column of module channel idx: 0-0x40 volume, then fine slides, pitch, panning 0x80-0xC0,
 * portamento to note and vibrato. */
void Music_ApplyVolumeColumn(u8 idx) {
    C *channel;
    E *voiceState;
    u8 column;
    u8 channelFlags;
    s32 t;

    channel = &gMusicModule->ch[idx];
    if (channel->slot != 0xff) {
        voiceState = GetE(gMusicModule, channel->slot);
    } else {
        voiceState = 0;
    }
    channelFlags = channel->f22;
    if (!(channelFlags & 4)) {
        return;
    }
    column = channel->f2;
    if (column <= 0x40) {
        channel->f5 = column;
        if (voiceState == 0) {
            return;
        }
        voiceState->f6 = channel->f5;
        voiceState->m |= 2;
        return;
    }
    if (column <= 0x4a) {
        channel->f5 += column - 0x41;
        if (channel->f5 > 0x40) {
            channel->f5 = 0x40;
        }
        if (voiceState == 0) {
            return;
        }
        voiceState->f6 = channel->f5;
        voiceState->m |= 2;
        return;
    }
    if (column <= 0x54) {
        if (channel->f5 > column - 0x4b) {
            channel->f5 = channel->f5 - (column - 0x4b);
        } else {
            channel->f5 = 0;
        }
        if (voiceState == 0) {
            return;
        }
        voiceState->f6 = channel->f5;
        voiceState->m |= 2;
        return;
    }
    if (column <= 0x5e) {
        channel->f22 |= 0x20;
        return;
    }
    if (column <= 0x68) {
        channel->f22 |= 0x20;
        return;
    }
    if (column <= 0x72) {
        if (column != 0x69) {
            channel->f10 = (column - 0x69) * 4;
        }
        channel->f22 |= 0x20;
        return;
    }
    if (column <= 0x7c) {
        if (column != 0x73) {
            channel->f10 = (column - 0x73) * 4;
        }
        channel->f22 |= 0x20;
        return;
    }
    if (column <= 0xc0) {
        channel->f7 = column - 0x80;
        if (voiceState != 0) {
            voiceState->f7 = channel->f7;
            voiceState->m |= 2;
        }
        return;
    }
    if (column <= 0xca) {
        if (channel->f1 != 0 && channel->f0 < 0x78 && (channelFlags & 1)) {
            if (column != 0xc1) {
                channel->f11 = data_0212769c[column - 0xc1];
            }
            t           = gMusicModule->xs[gMusicModule->q[channel->f1].f10[channel->f0]].f14 / 64;
            t           = t * (data_02136698[gMusicModule->q[channel->f1].fc[channel->f0]] / 64);
            channel->fc = t / 16;
            channel->f22 |= 0x20;
        }
        return;
    }
    if (column <= 0xd4) {
        if (column != 0xcb) {
            channel->f14 = (column - 0xcb) * 4;
        }
        channel->f22 |= 0x20;
    }
}
