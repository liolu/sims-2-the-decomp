/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gScreen;
void Bg_ResetAllLayers(void);

/* Closes the legal notice screen by resetting all the background layers of both screens. */
void CLegalMenu_Stop(void) {
    s32 *p;
    s32 screen;
    Bg_ResetAllLayers();
    screen = *(s32 *) &gScreen;
    if (screen == 0) {
        *(s32 *) &gScreen = 1;
    } else {
        *(s32 *) &gScreen = 0;
    }
    Bg_ResetAllLayers();
    screen = *(s32 *) &gScreen;
    if (screen == 0) {
        *(s32 *) &gScreen = 1;
    } else {
        *(s32 *) &gScreen = 0;
    }
}
