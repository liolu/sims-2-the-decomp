/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

struct Spr {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x130 - 0xc];
    s32 f130;
};

struct Obj : VA {
    Spr *spr;
    u8 pad8[8];
    u8 keys[16];
};

struct Money {
    s32 cur;
    s32 gain;
    s32 loss;
    u8 flag;
    void Add(s32 d) {
        cur += d;
        if (cur > 0xF423F) {
            cur = 0xF423F;
        } else if (cur < 0) {
            cur = 0;
        }
        if (d > 0) {
            flag = 1;
            gain += d;
            if (gain > 0xF423F || gain < 0) {
                gain = 0xF423F;
            }
        } else {
            loss -= d;
            if (loss > 0xF423F || loss < 0) {
                loss = 0xF423F;
            }
        }
    }
};

extern "C" {
void Game_ShowPopup(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 IInteractablePlaceable_DoAction(Obj *, s32);
u8 *ObjectDef_GetObject(s32);
void Pocket_AddItem(u8 *, s32);
extern s32 gGame;
extern u8 *gState;

/* Adds buying to the furniture: action 0x5E "Buy" costs twice the ObjectDef price, needs a pocket slot (6 maximum)
 * and stores the object; else the normal furniture action. */
s32 IInteractableMonthly_DoAction(Obj *self, s32 action) {
    u8 *g;
    s32 *p;
    s32 price;
    s32 cur;
    s32 d;

    if (self->keys[action] != 0x5E) {
        return IInteractablePlaceable_DoAction(self, action);
    }
    price = *(s16 *) (ObjectDef_GetObject(self->spr->id) + 0xE) * 2;
    g     = gState;
    if (((GameState *) g)->money < price) {
        Game_ShowPopup(gGame, 0x139, -1, 0, 0, 1);
        return 0;
    }
    if (((GameState *) g)->pocketCount >= 6) {
        Game_ShowPopup(gGame, 0x98B, -1, 0, 0, 1);
        return 0;
    }
    self->spr->flags |= 0x82;
    self->spr->flags &= ~1;
    Pocket_AddItem(((GameState *) gState)->player, self->spr->id);
    ((GameState *) gState)->unk_44D9 = 1;
    ((Money *) &((GameState *) gState)->money)->Add(-price);
    self->spr->f130 = 0;
    if (self != 0) {
        self->f1();
    }
    return 0;
}
}
