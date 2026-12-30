/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s32 WH_GetCurrentAid(s32 idx);
void Sound_Play(s32 id);
extern u8 *gStylus;
extern GameState *gState;
extern u8 data_ov010_02152da0;

/* Touch on the card under a monkey (actors 0x25 to 0x2A) at step 5: selects it as the target of a special card, or
 * plays the refusal sound 0x171. */
void CMooGooMonkey_OnMonkeyCardTouched(CMooGooMonkey *self) {
    u32 playerOffset;
    s32 monkeyIndex;
    s32 touchState;
    s32 curPlayer;
    u8 *playerRec;
    u8 *tbl;
    u8 b;
    u32 handSlot;
    s32 heldCard;

    playerOffset = (self->game)[0x1e6] * 0x28;
    if (((self->game) + playerOffset)[0x15b] & 1) {
        return;
    }
    if (*(u16 *) ((u8 *) self + 0xa) < 0x25 || *(u16 *) ((u8 *) self + 0xa) > 0x2a) {
        return;
    }
    if (*(s32 *) ((self->game) + 0xc) != 5) {
        return;
    }
    if (data_ov010_02152da0 == 0) {
        b = *gStylus;
        if (((u32) b << 27) >> 31) {
            touchState = 1;
        } else if (((u32) b << 29) >> 31) {
            touchState = 2;
        } else if (((u32) b << 26) >> 31) {
            touchState = 3;
        } else {
            goto zero;
        }
    } else if (data_ov010_02152da0 != 0) {
        tbl       = gState->wirelessSession;
        curPlayer = (self->game)[0x1e6];
        if (curPlayer < 0) {
            curPlayer = WH_GetCurrentAid(curPlayer);
        }
        touchState = tbl[curPlayer * 0x44 + 0x232];
    } else {
    zero:
        touchState = 0;
    }
    if (touchState != 1) {
        return;
    }
    monkeyIndex                                      = *(u16 *) ((u8 *) self + 0xa) - 0x25;
    *(u8 *) (*(u8 **) ((self->game) + 0x1b4) + 0x9c) = (u8) monkeyIndex;
    playerRec                                        = (self->game) + playerOffset;
    handSlot                                         = ((u32) (playerRec[0x159] << 24)) >> 28;
    if (!((self->game + monkeyIndex * 0x2c)[0x58] & 1)) {
        heldCard = playerRec[handSlot + 0x154];
        if (heldCard < 0x32 || heldCard > 0x33 || (self->game + monkeyIndex * 0x2c)[0x56] != 0) {
            *(s32 *) ((self->game) + 0xc) = 6;
        } else {
            Sound_Play(0x171);
        }
    } else {
        Sound_Play(0x171);
    }
}
