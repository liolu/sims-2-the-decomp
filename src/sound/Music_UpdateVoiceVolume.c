/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"
#include "nds_regs.h"

typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile u64 vu64;
typedef volatile s32 vs32;

static inline void CP_SetDiv32_32(u32 numer, u32 denom) {
    *(vu16 *) 0x04000280 = 0;
    *(vu32 *) 0x04000290 = numer;
    *(vu64 *) 0x04000298 = denom;
}
static inline void CP_WaitDiv(void) {
    while (*(vu16 *) 0x04000280 & 0x8000) {
    }
}

typedef struct {
    u16 *times;
    s8 *vals;
} Env;

typedef struct {
    u8 m : 2;
    u8 rest : 6;
} MB;

typedef struct {
    union {
        u32 w;
        s16 h;
    } u;
    u8 pad[0x14];
} V54;

typedef struct {
    s16 h;
    u8 pad[0x16];
} V56;

extern u8 *gMusicModule;
extern V54 data_02142554[];
extern V56 data_02142556[];
extern u8 data_02142ea8[];

/* Computes the left and right volume of voice voiceIndex: note, channel, instrument, module and music volumes,
 * volume and panning envelopes; 0 during the tremor cut. */
void Music_UpdateVoiceVolume(s32 voiceIndex) {
    u8 *base       = gMusicModule;
    u8 *voiceState = base + 0x93C + (voiceIndex << 5);
    Env *env       = NULL;
    u8 k           = 0;
    s32 vol;
    s32 pan;
    u8 basePan;

    if (voiceState[0xA] == 0xFF) {
        return;
    }
    if ((voiceState[0x10] & 0x80) && (base + 0x3C + voiceState[0xA] * 0x24)[3] == 9) {
        data_02142554[voiceIndex].u.w = 0;
        return;
    }
    if (voiceState[0xB] & 8) {
        s32 t0;
        s32 dt;
        env = *(Env **) (*(u8 **) (base + 4) + (voiceState[5] << 5) + 0x14);
        k   = voiceState[0x16];
        t0  = env->times[k];
        dt  = (&env->times[k])[1] - t0;
        CP_SetDiv32_32(((*(u16 *) (voiceState + 0x14) - t0) * ((&env->vals[k])[1] - env->vals[k])) << 8, dt);
    }
    vol = ((*(u8 **) gMusicModule + voiceState[9] * 0x24)[4] *
           ((*(u8 **) (gMusicModule + 4) + (voiceState[5] << 5))[8] * (data_02142ea8[4] * gMusicModule[0x2C]))) >>
          19;
    vol = (vol * (*(u16 *) (voiceState + 0x12) * (gMusicModule[0x38] * (gMusicModule + 0x3C + voiceState[0xA] * 0x24)[6]))) >>
          23;
    if (voiceState[0xB] & 8) {
        CP_WaitDiv();
        vol = vol * (*(vs32 *) REG_DIV_RESULT + (env->vals[k] << 8));
        vol = (vol * voiceState[6]) >> 4;
    } else {
        vol = vol * (voiceState[6] << 10);
    }
    if (voiceState[0xB] & 0x10) {
        s32 t0;
        s32 dt;
        env = *(Env **) (*(u8 **) (gMusicModule + 4) + (voiceState[5] << 5) + 0x18);
        k   = voiceState[0x1A];
        t0  = env->times[k];
        dt  = (&env->times[k])[1] - t0;
        CP_SetDiv32_32((*(u16 *) (voiceState + 0x18) - t0) * ((&env->vals[k])[1] - env->vals[k]), dt);
    }
    basePan = voiceState[7];
    pan     = basePan + (((voiceState[4] - (*(u8 **) (gMusicModule + 4) + (voiceState[5] << 5))[7]) *
                      (s8) (*(u8 **) (gMusicModule + 4) + (voiceState[5] << 5))[6]) >>
                     3);
    if (voiceState[0xB] & 0x10) {
        s32 m;
        CP_WaitDiv();
        m = *(vs32 *) REG_DIV_RESULT + env->vals[k];
        if (basePan < 0x20) {
            m *= basePan;
        } else {
            m *= 0x40 - basePan;
        }
        pan += m >> 5;
    }
    if (pan < 0) {
        pan = 0;
    } else if (pan > 0x40) {
        pan = 0x40;
    }
    data_02142554[voiceIndex].u.h = (vol * (0x40 - pan)) >> 15;
    data_02142556[voiceIndex].h   = (vol * pan) >> 15;
    ((MB *) (voiceState + 0x11))->m &= ~2;
}
