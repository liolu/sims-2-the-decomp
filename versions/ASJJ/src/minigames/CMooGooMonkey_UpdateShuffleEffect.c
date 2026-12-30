/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CMooGooMonkey_SetCardSprite(void *, s32, u8, void *);

/* Waits 40 frames, then shows the new card of the monkey (+0x9C) drawn by the Rainbow Gibbon and removes the
 * effect. */
void CMooGooMonkey_UpdateShuffleEffect(CMooGooMonkey *self) {
    u16 framesLeft;
    u8 *game;
    u8 *monkeyRec;
    s32 topSlot;
    framesLeft       = self->actorTimer;
    self->actorTimer = (u16) (framesLeft - 1);
    if (framesLeft != 0) {
        return;
    }
    game      = self->game;
    monkeyRec = game + self->unk_9C * 44;
    topSlot   = monkeyRec[0x56] - 1;
    CMooGooMonkey_SetCardSprite(game, *(s32 *) (monkeyRec + 0x34), monkeyRec[topSlot + 0x48], monkeyRec);
    self->menuId |= 130;
}
