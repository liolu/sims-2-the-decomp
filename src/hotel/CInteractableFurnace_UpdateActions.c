/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 *gState;
extern s32 data_0213e6f4;

static inline void ins(u8 *p, s32 c) {
    s32 i;
    s32 v;
    u8 *t;

    i = *(s32 *) (p + 8);
    if (i > *(s32 *) (p + 0xC)) {
        do {
            t = p + (i - 1);
            v = t[0x10];
            t = p + i;
            i -= 1;
            t[0x10] = v;
        } while (i > *(s32 *) (p + 0xC));
    }
    t                  = p + *(s32 *) (p + 0xC);
    t[0x10]            = c;
    *(s32 *) (p + 0xC) = *(s32 *) (p + 0xC) + 1;
    *(s32 *) (p + 8)   = *(s32 *) (p + 8) + 1;
}

/* Rebuilds the furnace actions: add or fill, "Furnace is full!"or"No fuel rods", and charge the metal detector
 * when more than one rod (charge time State+0x41DC). */
void CInteractableFurnace_UpdateActions(u8 *self) {
    s32 rodsIn;
    s32 rodsHeld;
    u8 *state;

    state    = gState;
    rodsIn   = ((GameState *) state)->unk_44C0;
    rodsHeld = ((GameState *) state)->player[12];
    if (rodsIn >= 6) {
        ins(self, 0x3B);
    } else if (rodsHeld == 0) {
        ins(self, 0x3C);
    } else {
        ins(self, 0x37);
        if (6 - rodsIn <= rodsHeld) {
            ins(self, 0x38);
        }
    }
    if (rodsIn <= 1) {
        return;
    }
    if ((*(s32 *) state & 8) == 0) {
        return;
    }
    if (((GameState *) state)->unk_41DC < data_0213e6f4) {
        ins(self, 0x39);
        return;
    }
    ins(self, 0x3A);
}
