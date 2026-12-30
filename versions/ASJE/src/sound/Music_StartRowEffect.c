/* compiler: 1.2/sp2 -thumb */
#include "m2c.h"

typedef struct {
    u32 f0;
    u8 p4[0x10];
    s32 f14;
    u8 p18[0xc];
} X;

typedef struct {
    u8 p0[0xc];
    u8 *fc;
    u8 *f10;
    void *f14;
    u8 p18[8];
} Q;

typedef struct {
    u8 f0;
    u8 f1;
    u8 volcol;
    u8 cmd;
    u8 param;
    u8 vol;
    u8 f6;
    u8 f7;
    u8 slot;
    u8 f9;
    u8 fa;
    u8 fb;
    s32 fc;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 f13;
    u8 f14;
    u8 f15;
    u8 f16;
    u8 p17;
    u8 f18;
    u8 f19;
    u8 f1a;
    u8 f1b;
    u8 f1c;
    u8 f1d;
    u8 p1e;
    u8 f1f : 4;
    u8 f1fh : 4;
    u8 f20;
    u8 w0 : 2;
    u8 w1 : 2;
    u8 w2 : 2;
    u8 w3 : 2;
    u8 f22;
    u8 p23;
} Y;

typedef struct {
    u32 f0;
    u8 p4[2];
    u8 vol;
    u8 f7;
    u8 note;
    u8 x;
    u8 a;
    u8 fl;
    u8 pc[4];
    u8 cnt;
    u8 m : 2;
    u8 n : 2;
    u8 rest : 4;
    u8 p12[0xe];
} E;

typedef struct {
    X *xs;
    Q *q;
    u8 *f8;
    u8 **fc;
    u8 p10[0x12];
    u16 h22;
    u8 p24[6];
    u8 f2a;
    u8 f2b;
    u8 gvol;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    u8 p30[4];
    u8 f34;
    u8 f35;
    u8 p36;
    u8 f37;
    u8 p38[3];
    u8 id;
    Y ys[64];
    E es[1];
} G;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
} C;

typedef struct {
    u8 v[3];
} T3;

typedef void (*FP3)(s32, s32, s32);

extern G *gMusicModule;
extern FP3 gMusicPool;
extern s32 *data_02136a6c;
extern T3 data_02136a60;
extern u8 gSoundMixer[];
extern C gSoftwareVoices[];

s32 Music_SlidePitch(s32, s32);
s32 Music_ApplyFineSlide(u8 *, s32, u32);
void Music_ReleaseVoice(u8, u32);
void Music_SetSlotTempo(u8, u16);

static inline E *GetE(G *g, u8 i) {
    return (E *) ((u8 *) g + 0x93c + (i << 5));
}

/* Handles the effect of channel channelIndex at the start of a row: speed, jumps, fine slides, volume, sample
 * position, special S effects, tempo, panning, Z marker. */
void Music_StartRowEffect(s32 channelIndex) {
    Y *channel;
    E *voiceState;
    C *softVoice;
    s32 i;
    s32 pitch;
    u32 marker;
    G *savedModule;
    G *module;
    s32 voiceIndex;

    channel = &gMusicModule->ys[channelIndex];
    if (channel->slot != 0xff) {
        voiceState = GetE(gMusicModule, channel->slot);
    } else {
        voiceState = 0;
    }
    if (!(channel->f22 & 8)) {
        return;
    }
    if (channel->cmd == 4 || channel->cmd == 11 || channel->cmd == 12) {
        if (channel->param == 0) {
            channel->param = channel->fb;
        } else {
            channel->fb = channel->param;
        }
        if (channel->param != 0) {
            channel->f22 |= Music_ApplyFineSlide(&channel->vol, channel->param, 0x40);
            if (voiceState != 0) {
                voiceState->vol = channel->vol;
                voiceState->m |= 2;
            }
        }
    }
    switch (channel->cmd) {
        case 1:
            if (channel->param == 0) {
                return;
            }
            gMusicModule->f2e = channel->param;
            gMusicModule->f2a = gMusicModule->f2e;
            return;
        case 2:
            gMusicModule->f35 = channel->param;
            gMusicModule->f34 = 0;
            gMusicModule->h22 = 0;
            return;
        case 3:
            gMusicModule->f34 = channel->param;
            gMusicModule->h22 = 0;
            return;
        case 5:
            if (channel->param == 0) {
                channel->param = channel->f10;
            } else {
                channel->f10 = channel->param;
            }
            if ((channel->param >> 4) == 0xf) {
                if (voiceState == 0) {
                    return;
                }
                voiceState->f0 = Music_SlidePitch(voiceState->f0, -((channel->param & 0xf) << 2));
                if (voiceState->f0 < 0x20) {
                    Music_ReleaseVoice(channel->slot, 0);
                }
                voiceState->m |= 1;
                return;
            }
            if ((channel->param >> 4) == 0xe) {
                if (voiceState == 0) {
                    return;
                }
                voiceState->f0 = Music_SlidePitch(voiceState->f0, -(channel->param & 0xf));
                if (voiceState->f0 < 0x20) {
                    Music_ReleaseVoice(channel->slot, 0);
                }
                voiceState->m |= 1;
                return;
            }
            channel->f22 |= 0x10;
            return;
        case 6:
            if (channel->param == 0) {
                channel->param = channel->f10;
            } else {
                channel->f10 = channel->param;
            }
            if ((channel->param >> 4) == 0xf) {
                if (voiceState == 0) {
                    return;
                }
                voiceState->f0 = Music_SlidePitch(voiceState->f0, (channel->param & 0xf) << 2);
                if (voiceState->f0 > 0x3fff800) {
                    Music_ReleaseVoice(channel->slot, 0);
                }
                voiceState->m |= 1;
                return;
            }
            if ((channel->param >> 4) == 0xe) {
                if (voiceState == 0) {
                    return;
                }
                voiceState->f0 = Music_SlidePitch(voiceState->f0, channel->param & 0xf);
                if (voiceState->f0 > 0x3fff800) {
                    Music_ReleaseVoice(channel->slot, 0);
                }
                voiceState->m |= 1;
                return;
            }
            channel->f22 |= 0x10;
            return;
        case 7:
            channel->f22 |= 0x10;
            if (channel->param == 0) {
                channel->param = channel->f11;
            } else {
                channel->f11 = channel->param;
            }
        case 12:
            if (channel->f1 == 0) {
                return;
            }
            if (channel->f0 >= 0x78) {
                return;
            }
            pitch       = gMusicModule->xs[gMusicModule->q[channel->f1].f10[channel->f0]].f14 / 64;
            pitch       = pitch * (data_02136a6c[gMusicModule->q[channel->f1].fc[channel->f0]] / 64);
            channel->fc = pitch / 16;
            return;
        case 8:
            channel->f22 |= 0x10;
            if ((channel->param & 0xf) != 0) {
                channel->f15 = (channel->param & 0xf) << 2;
            }
            if ((channel->param & 0xf0) == 0) {
                return;
            }
            channel->f14 = (channel->param >> 4) << 2;
            return;
        case 9:
            channel->f22 |= 0x10;
            if (voiceState == 0) {
                return;
            }
            voiceState->cnt = 0;
            return;
        case 10:
            channel->f22 |= 0x10;
            if (channel->param == 0) {
                channel->param = channel->f1c;
            } else {
                channel->f1c = channel->param;
            }
            if (voiceState == 0) {
                return;
            }
            if (gMusicModule->f2f & 0x10) {
                voiceState->cnt = 0;
            } else {
                voiceState->cnt = 2;
            }
            return;
        case 11:
            channel->f22 |= 0x10;
            return;
        case 13:
            channel->f6 = channel->param > 0x40 ? 0x40 : channel->param;
            if (voiceState == 0) {
                return;
            }
            voiceState->m |= 2;
            return;
        case 14:
            if (channel->param == 0) {
                channel->param = channel->f18;
            } else {
                channel->f18 = channel->param;
            }
            if (channel->param == 0) {
                return;
            }
            channel->f22 |= Music_ApplyFineSlide(&channel->f6, channel->param, 0x40);
            if (voiceState == 0) {
                return;
            }
            voiceState->m |= 2;
            return;
        case 15:
            if (channel->param == 0) {
                channel->param = channel->f12;
            } else {
                channel->f12 = channel->param;
            }
            if (!(channel->f22 & 1)) {
                return;
            }
            if (channel->slot == 0xff) {
                return;
            }
            softVoice = &gSoftwareVoices[channel->slot];
            softVoice->f0 += *(u16 *) &channel->f12 << 8;
            if (softVoice->f0 < softVoice->f10) {
                return;
            }
            if (softVoice->f14 == 0) {
                softVoice->f0 = 0;
            } else {
                softVoice->f0 = softVoice->f10 - softVoice->f14;
            }
            return;
        case 16:
            if (channel->param == 0) {
                channel->param = channel->f19;
            } else {
                channel->f19 = channel->param;
            }
            if (channel->param == 0) {
                return;
            }
            channel->f22 |= Music_ApplyFineSlide(&channel->f7, channel->param, 0x40);
            if (voiceState == 0) {
                return;
            }
            voiceState->f7 = channel->f7;
            voiceState->m |= 2;
            return;
        case 17:
            channel->f22 = 0x10;
            if (channel->param == 0) {
                channel->param = channel->f20;
            } else {
                channel->f20 = channel->param;
            }
            if (channel->param == 0) {
                return;
            }
            if (voiceState == 0) {
                return;
            }
            voiceState->cnt = channel->param & 0xf;
            return;
        case 18:
            channel->f22 = 0x10;
            if ((channel->param & 0xf) != 0) {
                channel->f16 = (channel->f16 & 0xf0) | (channel->param & 0xf);
            }
            if ((channel->param & 0xf0) != 0) {
                channel->f16 = (channel->f16 & 0xf) | (channel->param & 0xf0);
            }
            return;
        case 19:
            if (channel->param == 0) {
                channel->param = channel->f1a;
            } else {
                channel->f1a = channel->param;
            }
            switch (channel->param >> 4) {
                case 3:
                    if ((channel->param & 0xf) < 4) {
                        channel->w0 = channel->param & 0xf;
                    }
                    return;
                case 4:
                    if ((channel->param & 0xf) < 4) {
                        channel->w1 = channel->param & 0xf;
                    }
                    return;
                case 5:
                    if ((channel->param & 0xf) < 4) {
                        channel->w2 = channel->param & 0xf;
                    }
                    return;
                case 6:
                    gMusicModule->f37 = channel->param & 0xf;
                    return;
                case 7:
                    switch (channel->param & 0xf) {
                        case 0:
                        case 1:
                        case 2: {
                            T3 tbl = data_02136a60;
                            for (i = gSoundMixer[0x10] - 1; i >= 0; i--) {
                                if (channelIndex == gMusicModule->es[i].a) {
                                    Music_ReleaseVoice((u8) i, tbl.v[channel->param]);
                                }
                            }
                            return;
                        }
                        case 3:
                        case 4:
                        case 5:
                        case 6:
                            if (voiceState == 0) {
                                return;
                            }
                            voiceState->n = (channel->param & 0xf) - 3;
                            return;
                        case 7:
                            if (voiceState == 0) {
                                return;
                            }
                            voiceState->fl &= ~8;
                            return;
                        case 8:
                            if (voiceState == 0) {
                                return;
                            }
                            if (gMusicModule->q[channel->f1].f14 == 0) {
                                return;
                            }
                            voiceState->fl |= 8;
                            return;
                    }
                    return;
                case 8:
                    channel->f7 = ((channel->param & 0xf) * 0x40000) >> 16;
                    if (voiceState == 0) {
                        return;
                    }
                    voiceState->f7 = channel->f7;
                    voiceState->m |= 2;
                    return;
                case 10:
                    channel->f13 = channel->param & 0xf;
                    return;
                case 11:
                    if ((channel->param & 0xf) == 0) {
                        channel->f9 = gMusicModule->fc[gMusicModule->f8[gMusicModule->f2b]][0] - gMusicModule->h22;
                        return;
                    }
                    if (channel->fa == 0) {
                        channel->fa = (channel->param & 0xf) + 1;
                        return;
                    }
                    channel->fa--;
                    if (channel->fa != 0) {
                        return;
                    }
                    gMusicModule->f34 = channel->f9;
                    gMusicModule->f35 = gMusicModule->f2b;
                    gMusicModule->h22 = 0;
                    return;
                case 12:
                    if (voiceState == 0) {
                        return;
                    }
                    voiceState->cnt = channel->param & 0xf;
                    if (voiceState->cnt == 0) {
                        channel->param |= channel->f1f;
                        voiceState->cnt = channel->f1f;
                    } else {
                        channel->f1f = voiceState->cnt;
                    }
                    channel->f22 |= 0x10;
                    return;
            }
            break;
        case 20:
            if (channel->param == 0) {
                channel->param = channel->f1d;
            } else {
                channel->f1d = channel->param;
            }
            if (channel->param < 0x20) {
                channel->f22 |= 0x10;
                return;
            }
            Music_SetSlotTempo(gMusicModule->id, channel->param);
            return;
        case 21:
            channel->f22 |= 0x10;
            if ((channel->param & 0xf) != 0) {
                channel->f15 = (channel->param & 0xf) << 2;
            }
            if ((channel->param & 0xf0) == 0) {
                return;
            }
            channel->f14 = channel->param >> 4;
            return;
        case 23:
            if (channel->param == 0) {
                channel->param = channel->f1b;
            } else {
                channel->f1b = channel->param;
            }
            channel->f22 |= Music_ApplyFineSlide(&gMusicModule->gvol, channel->param, 0x80);
            for (voiceIndex = gSoundMixer[0x10] - 1; voiceIndex >= 0; voiceIndex--) {
                module = gMusicModule;
                if (module->id == gSoundMixer[voiceIndex + 0x634] && gSoftwareVoices[voiceIndex].f0 != 0) {
                    module->es[voiceIndex].m |= 2;
                }
            }
            return;
        case 24:
            channel->f7 = (u32) (channel->param * 0x10101) >> 18;
            if (voiceState == 0) {
                return;
            }
            voiceState->f7 = channel->f7;
            voiceState->m |= 2;
            return;
        case 26:
            channel->f22 |= 0x10;
            marker = channel->param;
            if (gMusicPool != 0) {
                savedModule = gMusicModule;
                gMusicPool(4, marker, 1);
                gMusicModule = savedModule;
            }
            return;
    }
}
