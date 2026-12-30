/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 items[0x28];
} Row;

typedef struct {
    u8 pad0[0x9e];
    u8 sel;
} Ui;

typedef struct {
    u8 pad0[0x154];
    Row rows[1];
} Obj;

s32 CMooGooMonkey_FindBonkoTarget(Obj *);
s32 CMooGooMonkey_FindGorillaTarget(Obj *);
s32 CMooGooMonkey_IsCardUseful(Obj *, s32);

static inline s32 Full(Obj *o) {
    s32 r = 0;
    s32 n = 0;
    s32 j;
    for (j = 0; j < 6; j++) {
        if (((u8 *) o)[j * 0x2c + 0x56] != 0) {
            n++;
        }
    }
    if (n >= 3) {
        r = 1;
    }
    return r;
}

/* Computer: fallback choice among its 5 cards; writes the card to outCard and its slot to outSlot, at worst the
 * first available card. */
void CMooGooMonkey_ChooseUsefulCard(Obj *self, s32 *outCard, s32 *outSlot) {
    u8 fallback[5];
    s32 playerIndex;
    s32 i;

    playerIndex = ((u8 *) self)[0x1e6];
    for (i = 0; i < 5; i++) {
        *outCard = self->rows[playerIndex].items[i];
        if (*outCard >= 0x30 && *outCard <= 0x31) {
            if (CMooGooMonkey_FindBonkoTarget(self) != 0) {
                break;
            }
            fallback[i] = 0;
        } else if (*outCard >= 0x32 && *outCard <= 0x33) {
            if (CMooGooMonkey_FindGorillaTarget(self) != 0) {
                break;
            }
            fallback[i] = 0;
        } else if (*outCard >= 0x34 && *outCard <= 0x35) {
            if (Full(self) != 0) {
                break;
            }
            fallback[i] = 0;
        } else if (*outCard != 0xff) {
            if (CMooGooMonkey_IsCardUseful(self, *outCard) != 0) {
                break;
            }
            fallback[i] = 1;
        } else {
            fallback[i] = 0;
        }
    }
    if (i < 5) {
        *outSlot = i;
        return;
    }
    for (i = 0; i < 5; i++) {
        if (fallback[i] == 1) {
            *outCard = self->rows[playerIndex].items[i];
            break;
        }
    }
    if (i < 5) {
        *outSlot = i;
        return;
    }
    for (i = 0; i < 5; i++) {
        *outCard = self->rows[playerIndex].items[i];
        if (*outCard != 0xff) {
            *outSlot                              = i;
            (*(Ui **) ((u8 *) self + 0x1b4))->sel = i;
            return;
        }
    }
}
