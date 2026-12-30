/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* The original recursed into itself and the compiler inlined two levels of that recursion (with the
   out-of-line div helpers Music_StartHwDiv/Music_GetHwDivResult/Music_HwDivide at the deeper levels); the inlined
   levels are written out here so this file emits only Music_UpdateTickLength. */

typedef struct {
    u8 pad[0x18];
    s32 x18;
    s32 x1c;
    u8 pad2[0x2d - 0x20];
    u8 x2d;
} Snd;

typedef struct {
    u8 pad[0x12];
    u16 x12;
} Cfg;

typedef struct {
    s32 f0;
    u8 *base;
    Snd *arr[3];
} Pool;

extern Snd *gMusicModule;
extern Pool gMusicPool;
extern Cfg gSoundMixer;

s32 Music_GetHwDivResult(void);
void Music_StartHwDiv(u32 arg0, u32 arg1);
s32 Music_HwDivide(s32 num, s32 den);

static inline s32 GetDiv(void) {
    volatile u16 *p = (volatile u16 *) 0x04000280;
    while (*p & 0x8000) {
    }
    return *(s32 *) 0x040002A0;
}

static inline void SetDiv(u32 arg0, u32 arg1) {
    volatile u32 *q;
    *(volatile u16 *) 0x04000280 = 0;
    *(volatile u32 *) 0x04000290 = arg0;
    q                            = (volatile u32 *) 0x04000298;
    *q                           = arg1;
    q[1]                         = 0;
}

static inline s32 Div(s32 num, s32 den) {
    SetDiv(num, den);
    return GetDiv();
}

/* Recomputes the tick length in samples (+0x18 and +0x1C) of player player (4 = all) from the mixing frequency and
 * the tempo in BPM (+0x2D). */
void Music_UpdateTickLength(s32 player) {
    Snd *module;
    s32 i;
    s32 j;
    s32 k;

    if (player == 4) {
        for (i = 0; i < 3; i++) {
            if (i == 4) {
                for (j = 0; j < 3; j++) {
                    if (j == 4) {
                        for (k = 0; k < 3; k++) {
                            Music_UpdateTickLength(k);
                        }
                    } else {
                        module = gMusicPool.arr[j];
                        if (module != NULL) {
                            gMusicModule      = module;
                            gMusicModule->x18 = Music_HwDivide(gSoundMixer.x12 << 15, (module->x2d << 1) / 5) << 1;
                            gMusicModule->x1c = gMusicModule->x18;
                        }
                    }
                }
            } else {
                module = gMusicPool.arr[i];
                if (module != NULL) {
                    gMusicModule = module;
                    Music_StartHwDiv(gSoundMixer.x12 << 15, (module->x2d << 1) / 5);
                    gMusicModule->x18 = Music_GetHwDivResult() << 1;
                    gMusicModule->x1c = gMusicModule->x18;
                }
            }
        }
        return;
    }
    module = gMusicPool.arr[player];
    if (module == NULL) {
        return;
    }
    gMusicModule      = module;
    gMusicModule->x18 = Div(gSoundMixer.x12 << 15, (module->x2d << 1) / 5) << 1;
    gMusicModule->x1c = gMusicModule->x18;
}
