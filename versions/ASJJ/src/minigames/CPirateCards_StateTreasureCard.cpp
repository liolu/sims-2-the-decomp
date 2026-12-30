/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
extern "C" s32 Sound_Play(s32);
extern "C" void Sound_SetPitch(s32, s32);
extern u8 gPirateCards;

/* State 9, card 0x12: plays sound 0x10A, waits 10 frames, adds 10 points to the active player and empties the
 * chest (+0x2E4 = 0). */
extern "C" void CPirateCards_StateTreasureCard(void) {
    u8 *game;
    s32 timer;
    s32 curPlayer;
    s32 *scores;
    game = *(u8 **) &gPirateCards;
    if (((CPirateCards *) game)->animTimer == 0xa) {
        Sound_SetPitch(Sound_Play(0x10a), 0x2000);
    }
    timer = ((CPirateCards *) game)->animTimer;
    if (timer > 0) {
        ((CPirateCards *) game)->animTimer = timer - 1;
        return;
    }
    curPlayer                        = ((CPirateCards *) game)->curPlayer;
    scores                           = (s32 *) (game + 0x2cc);
    scores[curPlayer]                = scores[curPlayer] + 0xa;
    ((CPirateCards *) game)->unk_2E4 = 0;
    ((CPirateCards *) game)->phase   = 1;
}
