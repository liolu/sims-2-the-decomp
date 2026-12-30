/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef volatile u16 vu16;

typedef struct {
    s16 *buf;
    u32 pos;
    u8 pad8[4];
    volatile u32 flags;
    u8 pad10[0x590 - 0x10];
    u8 f590;
    u8 pad591[0x65A - 0x591];
    u8 f65a;
    u8 f65b;
    s32 f65c;
} G848;

typedef struct {
    u8 pad0[0x58];
    u16 f58;
    u8 pad5a[6];
    u16 tick;
} GE48;

typedef struct {
    u8 pad0[0x18];
    s32 step;
    s32 pos;
    u8 pad20[8];
    u8 state;
} Voice;

typedef struct {
    u8 pad0[8];
    Voice *v[3];
} GD8;

extern G848 gSoundMixer;
extern GE48 gSoundDeclick;
extern u8 *gMusicModule;
extern GD8 gMusicPool;
extern u8 data_021428f8[];
extern u8 data_02142924[];
extern u8 data_02142954[];

void Music_TickSlot(s32 i);
void Sound_MixVoices(s32 n);
void SoundMixer_ApplyDeclick(s16 *buf, s32 n);
void SoundFilter_ProcessRing(void *a, void *b, s32 n);
void DC_FlushRange(void *p, u32 size);
void SND_StartTimer(u16 a, u8 b, u8 c, s32 d);

/* Mixer core: measures the time played with timer 3, advances the three music players and mixes the voices into
 * the 0x800-sample stereo buffer. */
void SoundMixer_Mix(void) {
    u8 *savedModule;
    s32 chunk;
    u32 nextPos;
    s32 i;
    s16 *output;
    s32 remaining;

    if (gSoundMixer.flags & 8) {
        remaining          = gSoundDeclick.tick;
        gSoundDeclick.tick = 0;
    } else {
        s32 elapsed;
        u16 timerValue;
        if (gSoundMixer.flags & 4) {
            return;
        }
        timerValue = *(vu16 *) 0x0400010C;
        elapsed    = timerValue - gSoundDeclick.tick;
        if (elapsed < 0) {
            elapsed += 0x10000;
        }
        remaining          = (elapsed << 2) & 0x7FF;
        gSoundDeclick.tick = timerValue;
    }
    savedModule = gMusicModule;
    while (remaining > 0) {
        chunk = remaining;
        for (i = 0; i < 3; i++) {
            if (gMusicPool.v[i] != NULL && gMusicPool.v[i]->state == 1) {
                if (gMusicPool.v[i]->pos <= 0x40000) {
                    Music_TickSlot(i);
                    gMusicPool.v[i]->pos += gMusicPool.v[i]->step;
                }
                if ((gMusicPool.v[i]->pos >> 16) < chunk) {
                    chunk = (gMusicPool.v[i]->pos >> 16) & ~3;
                }
            }
        }
        nextPos = gSoundMixer.pos + chunk;
        if (nextPos >= 0x800) {
            chunk   = 0x800 - gSoundMixer.pos;
            nextPos = 0;
        }
        if (chunk > 0) {
            output = gSoundMixer.buf + gSoundMixer.pos;
            Sound_MixVoices(chunk);
            if (gSoundMixer.f65c != 0) {
                SoundMixer_ApplyDeclick(output, (u32) chunk >= 32 ? 32 : chunk);
            }
            if (gSoundMixer.f590 != 7) {
                SoundFilter_ProcessRing(data_021428f8, data_02142924, chunk);
                SoundFilter_ProcessRing(data_021428f8, data_02142954, chunk);
            }
            remaining -= chunk;
            for (i = 0; i < 3; i++) {
                Voice *v = gMusicPool.v[i];
                if (v != NULL && v->state == 1) {
                    v->pos -= chunk << 16;
                }
            }
        }
        gSoundMixer.pos = nextPos;
    }
    DC_FlushRange(gSoundMixer.buf, 0x2000);
    gMusicModule = savedModule;
    if (gSoundMixer.flags & 8) {
        gSoundMixer.flags &= ~0xC;
        SND_StartTimer(gSoundDeclick.f58, gSoundMixer.f65a, gSoundMixer.f65b, 0);
    }
}
