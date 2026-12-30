/* compiler: 1.2/sp2p3  */
#include "classes.h"
/* func_02066c30 from sims-2-the/src/auto/func_02066c30.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef struct {
    u16 v;
} S16;
extern "C" {
extern void Bg_SetControl(s32, S16);

/* During VBlank, alternates between the two background planes +0xC0 to show the loaded rotating image without
 * tearing (+0x108, +0x109). */
void GPMenu_CCore_OnVBlank(u8 *self) {
    s32 buffer;

    if (((GPMenu_CCore *) self)->isRotatingImage == 0) {
        return;
    }
    if (((GPMenu_CCore *) self)->rotatingFrameReady == 0) {
        return;
    }
    ((GPMenu_CCore *) self)->portraitBuffer = (((GPMenu_CCore *) self)->portraitBuffer == 0);
    buffer                                  = ((GPMenu_CCore *) self)->portraitBuffer;
    Bg_SetControl(3, *(S16 *) (self + buffer * 2 + 0xC0));
}
}
