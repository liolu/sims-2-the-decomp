/* compiler: 1.2/sp2 -thumb */
#include "m2c.h"

typedef struct {
    u8 p0[4];
    u8 f4;
    u8 k;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 a;
    u8 fl;
    u8 p2[5];
    u8 m : 2;
    u8 n : 2;
    u8 rest : 4;
    u16 t;
    u8 p3[0xc];
} E;

typedef struct {
    u8 p0[6];
    u8 f6;
    u8 p7[0x1d];
} X;

typedef struct {
    u8 p0[8];
    u8 b8;
} Z;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 p3[6];
    u8 f9;
    u8 pa[2];
    u8 *fc;
    u8 *f10;
    Z *z[3];
} Q;

typedef struct {
    u8 f0;
    u8 f1;
    u8 p2[3];
    u8 f5;
    u8 f6;
    u8 f7;
    u8 slot;
    u8 p9[0x19];
    u8 f22;
    u8 p23;
} C;

typedef struct {
    X *xs;
    Q *q;
    u8 p8[0x33];
    u8 f3b;
    C ch[0x40];
    E es[1];
} G;

extern G *gMusicModule;
extern u8 gSoundMixer[];
extern u8 data_0214299c[];

void Mem_Set(void *, s32, s32);
void Music_ReleaseVoice(u8, u32);
void Music_StartNote(s32);
u8 SoundMixer_AllocVoice(void);

static inline E *GetE(G *g, u8 i) {
    return (E *) ((u8 *) g + 0x93c + (i << 5));
}

/* Triggers channel channelIndex: cuts or releases old notes according to the instrument (0x7E = cut, 0x7F =
 * release), allocates a voice; nonzero isPortamento = portamento, without restarting the note. */
void Music_TriggerChannel(s32 channelIndex, s32 isPortamento) {
    C *channel;
    Q *instr;
    E *voiceState;
    E *newState;
    G *module;
    s32 i;
    u8 noteKey;
    u8 sampleKey;

    voiceState = 0;
    module     = gMusicModule;
    channel    = &module->ch[channelIndex];
    instr      = &module->q[channel->f1];
    if (channel->slot != 0xff) {
        voiceState = GetE(module, channel->slot);
    }
    if (channel->f22 & 1) {
        if (channel->f0 == 0x7e) {
            Music_ReleaseVoice(channel->slot, 0);
            channel->slot = 0xff;
            return;
        }
        if (channel->f0 == 0x7f) {
            Music_ReleaseVoice(channel->slot, 0x12);
            return;
        }
        if (channel->f0 < 0x78 && isPortamento == 0) {
            if (voiceState != 0) {
                Music_ReleaseVoice(channel->slot, voiceState->n);
            }
            switch (instr->f1) {
                case 0:
                    break;
                case 1:
                    noteKey = instr->fc[channel->f0];
                    for (i = gSoundMixer[0x10] - 1; i >= 0; i--) {
                        if (channelIndex == gMusicModule->es[i].a && noteKey == gMusicModule->es[i].f8) {
                            Music_ReleaseVoice((u8) i, instr->f2);
                        }
                    }
                    break;
                case 2:
                    sampleKey = instr->f10[channel->f0];
                    for (i = gSoundMixer[0x10] - 1; i >= 0; i--) {
                        if (channelIndex == gMusicModule->es[i].a && sampleKey == gMusicModule->es[i].f9) {
                            Music_ReleaseVoice((u8) i, instr->f2);
                        }
                    }
                    break;
                case 3:
                    for (i = gSoundMixer[0x10] - 1; i >= 0; i--) {
                        if (channelIndex == gMusicModule->es[i].a && channel->f1 == gMusicModule->es[i].k) {
                            Music_ReleaseVoice((u8) i, instr->f2);
                        }
                    }
                    break;
            }
            channel->slot = SoundMixer_AllocVoice();
            if (channel->slot != 0xff) {
                data_0214299c[channel->slot] = gMusicModule->f3b;
            }
            if (channel->slot != 0xff) {
                voiceState = GetE(gMusicModule, channel->slot);
            } else {
                voiceState = 0;
            }
        }
    }
    if ((channel->f22 & 3) && channel->f1 != 0) {
        channel->f5 = gMusicModule->xs[instr->f10[channel->f0]].f6;
        if (channel->f0 < 0x78) {
            u8 v = instr->f9;
            if (!(v & 0x80)) {
                channel->f7 = v;
            }
        }
        if (channel->slot != 0xff) {
            if (isPortamento == 0) {
                if (channel->slot != 0xff) {
                    newState = GetE(gMusicModule, channel->slot);
                    Mem_Set(newState, 0, 0x20);
                    newState->a = 0xff;
                    newState->n = 0;
                    newState->t = 0x400;
                }
                Music_StartNote(channelIndex);
                for (i = 0; i < 3; i++) {
                    if (instr->z[i] != 0 && (instr->z[i]->b8 & 1)) {
                        voiceState->fl |= 8 << i;
                    }
                }
                return;
            }
            voiceState->f6 = channel->f5;
            voiceState->f7 = channel->f7;
            voiceState->m |= 2;
        }
    }
}
