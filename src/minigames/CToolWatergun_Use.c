/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK World_SendHeroMessage0x11(M2C_UNK);
extern s32 gScreen;

/* Uses the water gun: switches to the other screen and starts the world's water gun mode. */
void CToolWatergun_Use(void) {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    World_SendHeroMessage0x11(1);
    if (gScreen == 0) {
        gScreen = 1;
        return;
    }
    gScreen = 0;
}
