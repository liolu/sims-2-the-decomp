/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk0213d920 {
    s32 flags;
    u8 unk4[0x1C];
} Unk0213d920;

extern s32 gScreen;
extern s32 data_027e0004;
extern Unk0213d920 gFades[];

/* Starts the fade-out of the current screen, to black or white according to the set mode. */
void Fade_StartOut(void) {
    s32 screen           = gScreen;
    u32 mask             = data_027e0004 | (0x4000 << screen);
    u32 flags            = gFades[screen].flags | 6;
    data_027e0004        = mask;
    gFades[screen].flags = flags;
}
