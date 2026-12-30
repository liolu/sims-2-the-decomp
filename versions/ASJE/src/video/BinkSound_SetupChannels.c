/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Strm {
    u8 unk_00[0x6C];
    s32 unk_6C;
    u32 rate;
    s32 bits;
    s32 channels;
    u8 unk_7C[0x88 - 0x7C];
    s32 ch0;
    s32 ch1;
    s32 alarm;
    void *buf0;
    void *buf1;
    s32 size;
    u8 unk_A0[4];
    s32 unk_A4;
    u8 unk_A8[4];
    void *proc;
} Strm;

typedef enum {
    FMT8,
    FMT16
} Fmt;

void *radmalloc(s32 size);
void memset(void *p, s32 v, s32 n);
void SND_SetupChannelPcm(s32 ch, Fmt fmt, void *data, s32 loop, s32 start, s32 len, s32 vol, s32 shift, s32 timer, s32 pan);
s32 mult64anddiv(u32 rate, s32 a, s32 b);
void SND_SetupAlarm(s32 alarm, s32 tick, s32 period, void *cb, void *arg);
void BinkSound_OnAlarm(void *);
void BinkSound_FillStereo(void *);
void BinkSound_FillMono(void *);

/* Prepares the four-part ring buffer, the PCM8 or PCM16 channels (one or two) and the periodic alarm of a Bink
 * sound track. Returns 1 on success. */
s32 BinkSound_SetupChannels(Strm *track) {
    s32 timerPeriod;
    s32 realRate;

    timerPeriod = (0xFFB0FF + (track->rate >> 1)) / track->rate;
    realRate    = 0xFFB0FF / timerPeriod;
    track->size = ((realRate / 4) * track->bits / 8 + 3) & ~3;
    track->buf0 = radmalloc(track->size * track->channels);
    if (track->buf0 == 0) {
        return 0;
    }
    memset(track->buf0, 0, track->size * track->channels);
    SND_SetupChannelPcm(track->ch0, track->bits == 8 ? FMT8 : FMT16, track->buf0, 1, 0, track->size >> 2, 0x7F, 0, timerPeriod,
                        track->channels == 1 ? 0x40 : 0);
    track->unk_6C = mult64anddiv(track->rate, 0x10000, realRate);
    if (track->channels == 2) {
        track->buf1 = (u8 *) track->buf0 + track->size;
        SND_SetupChannelPcm(track->ch1, track->bits == 8 ? FMT8 : FMT16, track->buf1, 1, 0, track->size >> 2, 0x7F, 0,
                            timerPeriod, 0x7F);
    }
    track->unk_A4 = 1;
    track->proc   = track->channels == 2 ? (void *) BinkSound_FillStereo : (void *) BinkSound_FillMono;
    SND_SetupAlarm(track->alarm, 0, 0x7FD8, BinkSound_OnAlarm, track);
    return 1;
}
