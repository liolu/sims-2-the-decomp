/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" u8 *gPirateCards;

/* Cannon stage 1: when the explosion is over, destroys it, removes (+0x2F5 + 1) x 5 points from the other player's
 * score and returns to the play phase. */
extern "C" void CPirateCards_CannonStageExplode(void) {
    u8 *self;
    u8 *obj;
    s32 finished;
    s32 otherPlayer;

    self = gPirateCards;
    obj  = ((CPirateCards *) self)->effectSprite;
    if (obj == NULL) {
        return;
    }
    finished = (*(u32 *) (obj + 4) & 0x400000) != 0;
    if (finished == 0) {
        return;
    }
    if (obj != NULL) {
        ((VA *) obj)->f1();
    }
    *(void **) (self + 0x34C) = NULL;
    otherPlayer               = 1 - ((CPirateCards *) self)->curPlayer;
    ((s32 *) (self + 0x2CC))[otherPlayer] -= (s16) ((((CPirateCards *) self)->unk_2F5 + 1) * 5);
    ((CPirateCards *) self)->phase = 1;
}
