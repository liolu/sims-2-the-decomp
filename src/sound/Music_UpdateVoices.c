/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u8 p0[5];
    u8 k;
    u8 p1[4];
    u8 a;
    u8 fl;
    u8 p2[5];
    u8 m : 2;
    u8 rest : 6;
    u16 t;
    u8 p3[0xc];
} E;
typedef struct {
    u8 p[4];
    u8 *q;
    u8 p2[0x33];
    u8 id;
    u8 p3[0x900];
    E es[1];
} G;
typedef struct {
    s32 v[6];
} C;

extern u8 gSoundMixer[];
extern C gSoftwareVoices[];
extern G *gMusicModule;
extern void Music_ReleaseVoice(s32, s32);
extern void Music_TickEnvelope(s32, s32);
extern void Music_UpdateVoicePitch(s32);
extern void Music_UpdateVoiceVolume(s32);

/* On every tick, advances for all the module's voices the fade out and the three envelopes, then recomputes volume
 * and pitch if needed. */
void Music_UpdateVoices(void) {
    s32 i;
    G *g;
    E *voiceState;
    u16 fadeStep;

    for (i = gSoundMixer[0x10] - 1; i >= 0; i--) {
        if (gSoftwareVoices[i].v[0] != 0) {
            g          = gMusicModule;
            voiceState = &g->es[i];
            if (g->id == gSoundMixer[i + 0x634]) {
                if (voiceState->fl & 4) {
                    fadeStep = *(u16 *) (g->q + voiceState->k * 0x20 + 4);
                    if (voiceState->t >= fadeStep) {
                        voiceState->t = voiceState->t - fadeStep;
                        voiceState->m |= 2;
                    } else {
                        voiceState->t = 0;
                        Music_ReleaseVoice((u8) i, 0);
                        voiceState->fl = 0;
                        voiceState->m  = 0;
                    }
                }
                if (voiceState->fl & 8) {
                    Music_TickEnvelope((u8) i, 0);
                    voiceState->m |= 2;
                }
                if (voiceState->fl & 0x10) {
                    Music_TickEnvelope((u8) i, 1);
                    voiceState->m |= 2;
                }
                if (voiceState->fl & 0x20) {
                    Music_TickEnvelope((u8) i, 2);
                    voiceState->m |= 1;
                }
                if (voiceState->a != 0xFF) {
                    if (voiceState->m & 1) {
                        Music_UpdateVoicePitch((u8) i);
                    }
                    if (voiceState->m & 2) {
                        Music_UpdateVoiceVolume((u8) i);
                    }
                }
            }
        }
    }
}
