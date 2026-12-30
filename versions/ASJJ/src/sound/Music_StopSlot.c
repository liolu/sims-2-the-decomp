/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef void (*FP3)(s32, s32, s32);

typedef struct {
    u32 f0;
    u8 p4[0x24 - 4];
} X;

typedef struct {
    u8 p0[3];
    u8 flags;
    u8 p4[8];
    s32 a;
    s32 b;
    s32 c[3];
} Q;

typedef struct {
    X *xs;
    Q *qs;
    s32 f8;
    s32 *fc;
    u8 p10[0x28 - 0x10];
    u8 b28;
    u8 b29;
    u8 p2a[5];
    u8 b2f;
    u8 p30;
    u8 n31;
    u8 n32;
    u8 n33;
    u8 p34[7];
    u8 b3b;
} G;

typedef struct {
    FP3 cb;
    u8 *base;
    u8 p8[0xC];
    u32 used;
    u32 size;
} Pool;

extern G *gMusicModule;
extern Pool gMusicPool;
extern G *gMusicPlayers[];
extern u8 gSoundMixer[];

void Music_ReleaseVoice(u8 i, u32 flags);
void Mem_Free(s32);
void Music_ResumeSlot(s32);

/* Stops player player (4 = all): sends event 6 to the callback, cuts its voices and frees its data; stopping the
 * jingle (1) resumes the music (0). */
void Music_StopSlot(s32 player) {
    G *module;
    s32 voiceIndex;
    s32 i;
    s32 j;
    Q *instr;
    X *sample;

    if (player == 4) {
        for (i = 0; i < 3; i++) {
            Music_StopSlot(i);
        }
        return;
    }
    module = gMusicPlayers[player];
    if (module == NULL) {
        return;
    }
    gMusicModule = module;
    if (gMusicPool.cb != NULL) {
        gMusicPool.cb(6, 0, 1);
        gMusicModule = module;
    }
    if (gMusicModule->b28 == 1 || gMusicModule->b28 == 2) {
        for (voiceIndex = gSoundMixer[0x10] - 1; voiceIndex >= 0; voiceIndex--) {
            if (gMusicModule->b3b == gSoundMixer[0x634 + voiceIndex]) {
                Music_ReleaseVoice(voiceIndex, 0);
            }
        }
        gMusicModule->b28 = 0;
    }
    if (gMusicModule->b2f & 0x80) {
        if (gMusicModule->b29 & 4) {
            for (i = 1; i < gMusicModule->n31 + 1; i++) {
                instr = &gMusicModule->qs[i];
                if (instr->flags & 1) {
                    Mem_Free(instr->a);
                }
                if (instr->flags & 2) {
                    Mem_Free(instr->b);
                }
                for (j = 0; j < 3; j++) {
                    if (instr->flags & (4 << j)) {
                        Mem_Free(instr->c[j]);
                    }
                }
            }
            for (i = 1; i < gMusicModule->n32 + 1; i++) {
                sample = &gMusicModule->xs[i];
                if (sample->f0 != 0) {
                    if (sample->f0 & 0x80000000) {
                        Mem_Free(sample->f0 << 1);
                    } else {
                        Mem_Free(sample->f0);
                    }
                    sample->f0 = 0;
                }
            }
            for (i = 0; i < gMusicModule->n33; i++) {
                Mem_Free(gMusicModule->fc[i]);
            }
            Mem_Free(gMusicModule->f8);
            gMusicModule->f8 = 0;
            Mem_Free((s32) gMusicModule->qs);
            gMusicModule->qs = NULL;
            Mem_Free((s32) gMusicModule->xs);
            gMusicModule->xs = NULL;
            Mem_Free((s32) gMusicModule->fc);
            gMusicModule->fc = NULL;
            Mem_Free((s32) gMusicPlayers[player]);
            gMusicPlayers[player] = NULL;
            gMusicModule          = NULL;
        } else {
            gMusicPlayers[player] = NULL;
            gMusicModule          = NULL;
            gMusicPool.used       = 0;
        }
    }
    if (player == 1) {
        Music_ResumeSlot(0);
    }
}
