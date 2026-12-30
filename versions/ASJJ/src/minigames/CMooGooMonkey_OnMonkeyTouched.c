/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

u16 WH_GetCurrentAid(void);
M2C_UNK Sound_Play(s32);
extern u8 *gStylus;
extern GameState *gState;
extern u8 data_ov010_02152a00;

/* Touch on a monkey (actors 7 to 12) at step 1: prepares a bet on it if the monkey is still in play with a free
 * spot, otherwise plays the refusal sound 0x171. */
void CMooGooMonkey_OnMonkeyTouched(CMooGooMonkey *self) {
    s32 touchState;
    s32 b;
    s32 tmp;
    s32 ip;
    u8 *q;
    s32 curPlayer;
    s32 monkeyIndex;
    s32 hasRoom;
    u8 *ctx;
    u8 *base;
    s32 i;
    u8 *monkeyRec;
    s32 eliminated;

    ctx       = self->game;
    curPlayer = *(u8 *) (ctx + 0x1E6);
    if ((*(u8 *) (ctx + curPlayer * 0x28 + 0x15B) & 1) != 0) {
        return;
    }
    if (*(u16 *) ((u8 *) self + 0xA) < 7) {
        return;
    }
    if (*(u16 *) ((u8 *) self + 0xA) > 0xC) {
        return;
    }
    if (*(s32 *) (ctx + 0xC) != 1) {
        return;
    }
    if (data_ov010_02152a00 == 0) {
        b = *gStylus;
        if (((u32) (b << 27)) >> 31 != 0) {
            touchState = 1;
        } else if (((u32) (b << 29)) >> 31 != 0) {
            touchState = 2;
        } else if (((u32) (b << 26)) >> 31 != 0) {
            touchState = 3;
        } else {
            goto zero;
        }
    } else if (data_ov010_02152a00 != 0) {
        base = gState->wirelessSession;
        if (curPlayer < 0) {
            curPlayer = WH_GetCurrentAid();
        }
        touchState = *(u8 *) (base + curPlayer * 0x4c + 0x232);
    } else {
    zero:
        touchState = 0;
    }
    if (touchState != 1) {
        return;
    }
    tmp                = *(u16 *) ((u8 *) self + 0xA);
    q                  = *(u8 **) (self->game + 0x1B4);
    monkeyIndex        = tmp - 7;
    *(s8 *) (q + 0x9C) = monkeyIndex;
    ctx                = self->game;
    hasRoom            = 0;
    monkeyRec          = ctx + monkeyIndex * 0x2C;
    eliminated         = *(u8 *) (monkeyRec + 0x58) & 1;
    if (eliminated == 0) {
        for (i = 0; i < 4; i++) {
            if (*(u8 *) (((u8 **) monkeyRec)[i + 14] + 0x80) == 0) {
                hasRoom = 1;
                break;
            }
        }
    }
    if (hasRoom != 0) {
        if ((*(u8 *) (ctx + (u32) monkeyIndex * 0x2C + 0x58) & 1) == 0) {
            *(s32 *) (ctx + 0xC) = 2;
            return;
        }
    }
    Sound_Play(0x171);
}
