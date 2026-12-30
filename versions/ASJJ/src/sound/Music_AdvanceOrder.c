/* compiler: 1.2/sp2p3 -thumb */
#include "m2c.h"

typedef struct {
    u8 p0[8];
    u8 *list;
    u8 p1[0x1c];
    u8 f28;
    u8 f29;
    u8 p2;
    u8 cur;
    u8 p3[4];
    u8 lim;
    u8 p4[3];
    u8 f34;
    u8 f35;
    u8 p5[5];
    u8 id;
} G;

typedef void (*FP3)(s32, s32, s32);

extern G *gMusicModule;
extern FP3 gMusicPool;
extern u8 gSoundMixer[];

void Music_ReleaseVoice(s32, s32);
void Music_SeekSlot(s32, s32, s32);
void Music_ResumeSlot(s32);

/* Moves to the next pattern of the order list (0xFE = skip, 0xFF = end); at the end, loops if flag 1 of +0x29 is
 * set, else stops and returns 1. */
s32 Music_AdvanceOrder(void) {
    G *module;
    G *savedModule;
    s32 i;
    u8 *ownerPtr;
    u8 order;
    u8 orderCount;

    gMusicModule->cur = gMusicModule->f35;
    while ((module = gMusicModule, orderCount = module->lim, order = module->cur, order < orderCount) &&
           module->list[order] == 0xFE) {
        module->cur = module->cur + 1;
        if (gMusicPool != 0) {
            savedModule = gMusicModule;
            gMusicPool(5, 0, 1);
            gMusicModule = savedModule;
        }
    }
    if (order >= orderCount || module->list[order] == 0xFF) {
        if ((module->f29 & 1) != 0) {
            module->cur = 0;
            if (gMusicPool != 0) {
                savedModule = gMusicModule;
                gMusicPool(1, 0, 1);
                gMusicModule = savedModule;
            }
        } else {
            i = gSoundMixer[0x10] - 1;
            if (i >= 0) {
                ownerPtr = gSoundMixer + i;
                do {
                    if (gMusicModule->id == ownerPtr[0x634]) {
                        Music_ReleaseVoice((u8) i, 0);
                    }
                    ownerPtr--;
                    i--;
                } while (i >= 0);
            }
            gMusicModule->f28 = 0;
            savedModule       = gMusicModule;
            order             = savedModule->id;
            if (gMusicPool != 0) {
                gMusicPool(0, order, 1);
                gMusicModule = savedModule;
            }
            if (gMusicModule->id == 1) {
                Music_ResumeSlot(0);
                gMusicModule = 0;
            }
            return 1;
        }
    }
    module = gMusicModule;
    Music_SeekSlot(module->id, module->cur, module->f34);
    module            = gMusicModule;
    module->f35       = module->cur + 1;
    gMusicModule->f34 = 0;
    return 0;
}
