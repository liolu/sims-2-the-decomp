/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u8 pad[0x38];
    volatile u8 cur;
    u8 tgt;
    u8 step;
    u8 id;
} S1;
typedef struct {
    u8 f : 2;
    u8 rest : 6;
} B1;
extern S1 *gMusicModule;
extern u8 gSoundMixer[];
extern s32 gSoftwareVoices[];

/* Moves the module's master volume (+0x38) towards its target (+0x39) by step +0x3A on every tick, and requests
 * recomputing the volume of its voices. */
void Music_UpdateFade(void) {
    s32 fadeStep, target, current;
    s32 i;
    S1 *P;
    P        = gMusicModule;
    fadeStep = P->step;
    if (fadeStep != 0) {
        target  = P->tgt;
        current = P->cur;
        if ((u32) current > (u32) target) {
            if (current - fadeStep <= target) {
                P->cur             = target;
                gMusicModule->step = 0;
            } else {
                P->cur = P->cur - fadeStep;
            }
        } else if ((u32) current < (u32) target) {
            if (current + fadeStep >= target) {
                P->cur             = target;
                gMusicModule->step = 0;
            } else {
                P->cur = P->cur + fadeStep;
            }
        } else {
            P->step = 0;
        }
        for (i = gSoundMixer[0x10] - 1; i >= 0; i--) {
            if (gMusicModule->id == gSoundMixer[i + 0x634] && *(s32 *) ((u8 *) gSoftwareVoices + i * 0x18) != 0) {
                B1 *p = (B1 *) ((u8 *) gMusicModule + 0x94d + i * 0x20);
                p->f  = (u8) (p->f | 2);
            }
        }
    }
}
