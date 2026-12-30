/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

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

struct Ent {
    u8 pad0[0x78];
    u8 pos[0xB0];
    u8 queue[4];
};

struct Msg {
    u8 pad0[0x10];
    Ent *ent;
    s16 kind;
    u8 pad16[6];
};

struct Obj {
    void *vt;
    Ent *ent;
    u8 pad8[0x20];
    Ent *target;
    u8 ok;
};

extern "C" {
void Actor_PushController(Ent *, s32, void *, s32);
void ControllerParams_Dtor(void *);
void CControllerManager_SendMessage(void *, s32, void *, s32);
void CMessageControllerParams_Ctor(void *);
void Game_OpenMenu(s32, s32, s32, s32, Ent *, s32);
s32 Random_GetRange(s32, s32);
s32 Sound_PlayAt(s32, void *);
extern s32 gGame;
extern GameState *gState;

/* 10: notifies the Sim (0x54); 0x2F: takes 1 simoleon and opens the scratch game (menu 17); 0x31: result, wins 1
 * to 20 if arg is 1. */
s32 CLotteryTicketController_OnMessage(Obj *self, s32 msg, s32 arg) {
    switch (msg) {
        case 10:
            self->target = (Ent *) arg;
            CControllerManager_SendMessage(self->target->queue, 0x54, self->ent, 2);
            return 0;
        case 47:
            ((Money *) &gState->money)->Add(-1);
            Game_OpenMenu(gGame, 0x11, 1, 0, self->ent, 0);
            Sound_PlayAt(0x15C, self->ent->pos);
            return 2;
        case 48:
            return 0;
        case 49: {
            Msg messageParams;
            CMessageControllerParams_Ctor(&messageParams);
            messageParams.ent  = self->target;
            messageParams.kind = 2;
            Actor_PushController(self->ent, 0x21, &messageParams, 0);
            self->ok = arg;
            if (self->ok == 1) {
                ((Money *) &gState->money)->Add(Random_GetRange(1, 0x14));
                Sound_PlayAt(0x172, self->ent->pos);
            }
            Game_OpenMenu(gGame, 0xC, 1, 0, 0, 0);
            ControllerParams_Dtor(&messageParams);
            return 2;
        }
    }
    return 0;
}
}
