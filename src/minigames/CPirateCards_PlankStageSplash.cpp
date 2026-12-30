/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual M2C_UNK f1();
};

extern "C" void *gPirateCards;

/* Plank stage 4: waits for the end of the splash animation, destroys the sprite and sets state +0x2F0 back to 1
 * (play). */
extern "C" void CPirateCards_PlankStageSplash(void) {
    s32 finished;
    void *splash;
    void *pirateCards;

    pirateCards = gPirateCards;
    if (M2C_FIELD((void *) ((CPirateCards *) pirateCards)->effectSprite, s32 *, 4) & 0x400000) {
        finished = 1;
    } else {
        finished = 0;
    }
    if (finished == 0) {
        return;
    }
    splash = (void *) ((CPirateCards *) pirateCards)->effectSprite;
    if (splash != NULL) {
        if (splash != NULL) {
            ((VC0 *) (splash))->f1();
        }
        ((CPirateCards *) pirateCards)->effectSprite = 0;
    }
    ((CPirateCards *) pirateCards)->phase = 1;
}
