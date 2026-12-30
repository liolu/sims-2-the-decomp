/* compiler: 1.2/sp2 -thumb */
#include "m2c.h"

typedef struct {
    u32 f0;
    u8 p4[0x10];
    s32 f14;
    u8 p18[0xc];
} X;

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
    u32 fc;
    u8 f10;
    u8 p11[3];
    u8 f14;
    u8 p15[0xd];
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
    u8 pa[5];
    u8 ff;
    u8 cnt;
    u8 m : 2;
    u8 rest : 6;
    u8 p12[0xe];
} E;

typedef struct {
    X *xs;
    u8 p4[0x22];
    u8 nch;
    u8 p27[3];
    u8 f2a;
    u8 p2b;
    u8 gvol;
    u8 f2d;
    u8 f2e;
    u8 p2f[0xc];
    u8 id;
    Y ys[64];
    E es[1];
} G;

typedef struct {
    s32 v[6];
} C;

typedef void (*FP3)(s32, s32, s32);

extern G *gMusicModule;
extern FP3 gMusicPool;
extern s32 *data_02136bac;
extern u8 gSoundMixer[];
extern C gSoftwareVoices[];

u32 Music_SlidePitch(u32, s32);
void Music_TickTonePortamento(u8);
void Music_ReleaseVoice(u8, u32);
void Music_StartNote(u8);
void Music_TriggerChannel(u8, u8);
void Music_ApplyVolumeColumn(u8);
void Music_SetSlotTempo(u8, u16);

/* Applies on every tick the continuous effects of all channels (slides, vibrato, tremor, arpeggio, retrig, tempo,
 * global volume), coded as in Impulse Tracker (1 = A, 26 = Z). */
void Music_TickEffects(void) {
    s32 i;
    s32 j;
    G *module;
    G *modulePtr;
    Y *channel;
    E *voiceState;
    G *savedModule;
    u8 effectByte;
    s32 portamento;
    u32 retrigMode;
    u8 *globalVolume;

    for (i = gMusicModule->nch - 1; i >= 0; i--) {
        module  = gMusicModule;
        channel = &module->ys[i];
        if (channel->slot != 0xff) {
            voiceState = &module->es[channel->slot];
        } else {
            voiceState = NULL;
        }
        if (channel->f22 & 0x10) {
            if (voiceState != NULL) {
                switch (channel->cmd) {
                    case 5:
                        voiceState->f0 = Music_SlidePitch(voiceState->f0, -(channel->param << 2));
                        if (voiceState->f0 < 0x20) {
                            Music_ReleaseVoice(channel->slot, 0);
                        }
                        voiceState->m |= 1;
                        break;
                    case 6:
                        voiceState->f0 = Music_SlidePitch(voiceState->f0, channel->param << 2);
                        if (voiceState->f0 > 0x3fff800) {
                            Music_ReleaseVoice(channel->slot, 0);
                        }
                        voiceState->m |= 1;
                        break;
                    case 9:
                        voiceState->cnt--;
                        if (voiceState->cnt == 0) {
                            voiceState->cnt = (channel->param & 0xf) | 0x80;
                            voiceState->m |= 2;
                        } else if (voiceState->cnt == 0x80) {
                            voiceState->cnt = channel->param >> 4;
                            voiceState->m |= 2;
                        }
                        break;
                    case 10:
                        switch (voiceState->cnt) {
                            case 0:
                                voiceState->cnt = 1;
                                voiceState->f0  = gMusicModule->xs[voiceState->x].f14 / 64 *
                                                 (data_02136bac[voiceState->note + (channel->param & 0xf)] / 64) / 16;
                                break;
                            case 1:
                                voiceState->cnt = 2;
                                voiceState->f0  = gMusicModule->xs[voiceState->x].f14 / 64 *
                                                 (data_02136bac[voiceState->note + (channel->param >> 4)] / 64) / 16;
                                break;
                            case 2:
                                voiceState->cnt = 0;
                                voiceState->f0 =
                                    gMusicModule->xs[voiceState->x].f14 / 64 * (data_02136bac[voiceState->note] / 64) / 16;
                                break;
                        }
                        voiceState->m |= 1;
                        break;
                    case 17:
                        voiceState->cnt--;
                        if (voiceState->cnt == 0) {
                            voiceState->cnt = channel->param & 0xf;
                            Music_StartNote((u8) i);
                            retrigMode = channel->param >> 4;
                            if (retrigMode < 8) {
                                if (retrigMode != 0) {
                                    if (retrigMode <= 5) {
                                        channel->vol = channel->vol - (u8) (1 << (retrigMode - 1));
                                    } else if (retrigMode == 6) {
                                        channel->vol = (channel->vol * 0xaaaa) >> 16;
                                    } else {
                                        channel->vol = channel->vol >> 1;
                                    }
                                    if (channel->vol > 0x40) {
                                        channel->vol = 0;
                                    }
                                }
                            } else if (retrigMode != 8) {
                                if (retrigMode <= 0xd) {
                                    channel->vol = channel->vol + (u8) (1 << (retrigMode - 0xd));
                                } else if (retrigMode == 0xe) {
                                    channel->vol = channel->vol + (u8) (channel->vol >> 1);
                                } else {
                                    channel->vol = channel->vol << 1;
                                }
                                if (channel->vol > 0x40) {
                                    channel->vol = 0x40;
                                }
                            }
                            voiceState->vol = channel->vol;
                            voiceState->m |= 3;
                        }
                        break;
                    case 18:
                        voiceState->cnt++;
                        voiceState->m |= 2;
                        break;
                    case 19:
                        if ((channel->param >> 4) == 0xc) {
                            modulePtr = gMusicModule;
                            if (modulePtr->f2a != modulePtr->f2e) {
                                voiceState->cnt--;
                                if (voiceState->cnt == 0) {
                                    channel->f22 &= ~0x10;
                                    Music_ReleaseVoice(channel->slot, 0);
                                }
                            }
                        }
                        break;
                    case 20:
                        effectByte = channel->param;
                        if (effectByte < 0x10) {
                            modulePtr = gMusicModule;
                            Music_SetSlotTempo(modulePtr->id, modulePtr->f2d + effectByte);
                        } else {
                            modulePtr = gMusicModule;
                            Music_SetSlotTempo(modulePtr->id, modulePtr->f2d - (effectByte - 0x10));
                        }
                        break;
                    case 23:
                        effectByte   = channel->param;
                        globalVolume = &module->gvol;
                        if ((effectByte & 0xf0) == 0) {
                            if (*globalVolume > effectByte) {
                                *globalVolume = *globalVolume - effectByte;
                            } else {
                                *globalVolume = 0;
                            }
                        } else if ((effectByte & 0xf) == 0) {
                            *globalVolume = *globalVolume + (effectByte >> 4);
                            if (*globalVolume > 0x80) {
                                *globalVolume = 0x80;
                            }
                        }
                        for (j = gSoundMixer[0x10] - 1; j >= 0; j--) {
                            modulePtr = gMusicModule;
                            if (modulePtr->id == gSoundMixer[j + 0x634] && gSoftwareVoices[j].v[0] != 0) {
                                modulePtr->es[j].m |= 2;
                            }
                        }
                        break;
                    case 25:
                        voiceState->cnt++;
                        voiceState->m |= 2;
                        break;
                }
                if (channel->cmd == 7 || channel->cmd == 0xc) {
                    Music_TickTonePortamento((u8) i);
                }
                if (channel->cmd == 8 || channel->cmd == 0x15 || channel->cmd == 0xb) {
                    voiceState->ff = voiceState->ff + channel->f14;
                    voiceState->m |= 1;
                }
            }
            switch (channel->cmd) {
                case 4:
                case 11:
                case 12:
                    effectByte = channel->fb;
                    if ((effectByte & 0xf0) == 0) {
                        if (channel->vol > effectByte) {
                            channel->vol = channel->vol - effectByte;
                        } else {
                            channel->vol = 0;
                        }
                    } else if ((effectByte & 0xf) == 0) {
                        channel->vol = channel->vol + (effectByte >> 4);
                        if (channel->vol > 0x40) {
                            channel->vol = 0x40;
                        }
                    }
                    if (voiceState != NULL) {
                        voiceState->vol = channel->vol;
                        voiceState->m |= 2;
                    }
                    break;
                case 14:
                    effectByte = channel->param;
                    if ((effectByte & 0xf0) == 0) {
                        if (channel->f6 > effectByte) {
                            channel->f6 = channel->f6 - effectByte;
                        } else {
                            channel->f6 = 0;
                        }
                    } else if ((effectByte & 0xf) == 0) {
                        channel->f6 = channel->f6 + (effectByte >> 4);
                        if (channel->f6 > 0x40) {
                            channel->f6 = 0x40;
                        }
                    }
                    if (voiceState != NULL) {
                        voiceState->m |= 2;
                    }
                    break;
                case 16:
                    effectByte = channel->param;
                    if ((effectByte & 0xf0) == 0) {
                        if (channel->f7 > effectByte) {
                            channel->f7 = channel->f7 - effectByte;
                        } else {
                            channel->f7 = 0;
                        }
                    } else if ((effectByte & 0xf) == 0) {
                        channel->f7 = channel->f7 + (effectByte >> 4);
                        if (channel->f7 > 0x40) {
                            channel->f7 = 0x40;
                        }
                    }
                    if (voiceState != NULL) {
                        voiceState->f7 = channel->f7;
                        voiceState->m |= 2;
                    }
                    break;
                case 19:
                    effectByte = channel->param;
                    if ((effectByte >> 4) == 0xd) {
                        modulePtr = gMusicModule;
                        if (modulePtr->f2a != modulePtr->f2e) {
                            channel->param = effectByte - 1;
                            if ((channel->param & 0xf) == 0) {
                                channel->f22 &= ~0x10;
                                if ((channel->f22 & 0x20) && channel->volcol >= 0xc1 && channel->volcol <= 0xca) {
                                    portamento = 1;
                                } else {
                                    portamento = 0;
                                }
                                Music_TriggerChannel((u8) i, portamento);
                                Music_ApplyVolumeColumn((u8) i);
                            }
                        }
                    }
                    break;
                case 26:
                    effectByte = channel->param;
                    if (gMusicPool != NULL) {
                        savedModule = gMusicModule;
                        gMusicPool(4, effectByte, 0);
                        gMusicModule = savedModule;
                    }
                    break;
            }
        }
        if (channel->f22 & 0x20) {
            effectByte = channel->volcol;
            if (effectByte <= 0x5e) {
                channel->vol = channel->vol + (effectByte - 0x55);
                if (channel->vol > 0x40) {
                    channel->vol = 0x40;
                }
                if (voiceState != NULL) {
                    voiceState->vol = channel->vol;
                    voiceState->m |= 2;
                }
            } else if (effectByte <= 0x68) {
                channel->vol = channel->vol - (effectByte - 0x5f);
                if (channel->vol > 0x40) {
                    channel->vol = 0;
                }
                if (voiceState != NULL) {
                    voiceState->vol = channel->vol;
                    voiceState->m |= 2;
                }
            } else if (voiceState != NULL) {
                if (effectByte <= 0x72) {
                    voiceState->m |= 1;
                    voiceState->f0 = Music_SlidePitch(voiceState->f0, -(channel->f10 << 2));
                    if (voiceState->f0 < 0x20) {
                        Music_ReleaseVoice(channel->slot, 0);
                    }
                } else if (effectByte <= 0x7c) {
                    voiceState->m |= 1;
                    voiceState->f0 = Music_SlidePitch(voiceState->f0, channel->f10 << 2);
                    if (voiceState->f0 > 0x3fff800) {
                        Music_ReleaseVoice(channel->slot, 0);
                    }
                } else if (effectByte <= 0xca) {
                    Music_TickTonePortamento((u8) i);
                } else if (effectByte <= 0xd4) {
                    voiceState->m |= 1;
                    voiceState->ff = voiceState->ff + channel->f14;
                }
            }
        }
    }
}
