/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern SisyphusState *gArcadeSisyphus;
extern u8 *gPad;

/* Sisyphus machine: each B press adds 2 momentum (31 at most), which drops faster and faster; momentum adds to the
 * score and at zero the boulder falls back. */
void ArcadeSisyphus_UpdatePush(void) {
    gArcadeSisyphus->framesSincePress += 1;
    gArcadeSisyphus->countdown -= 1;
    if (gArcadeSisyphus->countdown <= 0) {
        gArcadeSisyphus->speedupCount += 1;
        if (gArcadeSisyphus->speedupCount >= gArcadeSisyphus->speedupLimit) {
            gArcadeSisyphus->speedupLimit += 3;
            gArcadeSisyphus->speedupCount = 0;
            gArcadeSisyphus->countdownDelay -= 1;
        }
        gArcadeSisyphus->momentum -= 1;
        gArcadeSisyphus->countdown = gArcadeSisyphus->countdownDelay;
        if (gArcadeSisyphus->momentum < 0) {
            gArcadeSisyphus->momentum = 0;
        }
    }
    if ((*(u16 *) (gPad + 6) & 2) != 0) {
        gArcadeSisyphus->framesSincePress = 0;
        gArcadeSisyphus->momentum += 2;
        if (gArcadeSisyphus->momentum >= 0x20) {
            gArcadeSisyphus->momentum = 0x1F;
        }
    }
    gArcadeSisyphus->score += gArcadeSisyphus->momentum;
    if (gArcadeSisyphus->isDemo == 0) {
        if (gArcadeSisyphus->score >= gArcadeSisyphus->record) {
            gArcadeSisyphus->record = gArcadeSisyphus->score;
        }
    }
    if (gArcadeSisyphus->momentum <= 0) {
        gArcadeSisyphus->phase = 2;
    }
    gArcadeSisyphus->animFrame = (gArcadeSisyphus->score / 100) % 4;
}
