/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
} Nib;

extern u16 WH_GetCurrentAid(void);
extern u8 data_ov010_02152a00;
extern u8 *gStylus;
extern u8 *gState;

/* Touch on a hand card (actors 0x2B to 0x2F) at step 3: stores its slot at +0x159 of the player and goes to step
 * 4, playing the card. */
void CMooGooMonkey_OnHandCardTouched(CMooGooMonkey *self) {
    u8 *game;
    u8 *q;
    u8 *cell;
    s32 curPlayer;
    s32 playerOffset;
    s32 touchState;
    s32 handSlot;
    s32 actorSlot;
    u8 ee;
    u8 bb;
    u16 w;

    game         = self->game;
    curPlayer    = game[0x1e6];
    playerOffset = curPlayer * 40;
    if (game[playerOffset + 0x15b] & 1) {
        return;
    }
    w = *(u16 *) ((u8 *) self + 0xa);
    if (w < 0x2b) {
        return;
    }
    if (w > 0x2f) {
        return;
    }
    if (*(s32 *) (game + 0xc) != 3) {
        return;
    }
    if (data_ov010_02152a00 == 0) {
        bb = *gStylus;
        if (((u32) (bb << 0x1b) >> 0x1f) != 0) {
            touchState = 1;
        } else if (((u32) (bb << 0x1d) >> 0x1f) != 0) {
            touchState = 2;
        } else if (((u32) (bb << 0x1a) >> 0x1f) != 0) {
            touchState = 3;
        } else {
            goto zero_cls;
        }
    } else if (data_ov010_02152a00 != 0) {
        q = *(u8 **) (gState + 0x4000 + 0x7a4);
        if ((s32) curPlayer < 0) {
            curPlayer = WH_GetCurrentAid();
        }
        touchState = *(u8 *) (q + curPlayer * 0x4c + 0x232);
    } else {
    zero_cls:
        touchState = 0;
    }
    if (touchState != 1) {
        return;
    }
    w                                              = *(u16 *) ((u8 *) self + 0xa);
    actorSlot                                      = w - 0x25;
    *(u8 *) (*(u8 **) (self->game + 0x1b4) + 0x9c) = actorSlot;
    handSlot                                       = actorSlot - 6;
    if ((self->game + playerOffset)[handSlot + 0x154] == 0xff) {
        return;
    }
    cell                                = self->game + 0x159;
    ee                                  = (u8) handSlot;
    ((Nib *) (cell + playerOffset))->hi = ee;
    *(s32 *) (self->game + 0xc)         = 4;
}
