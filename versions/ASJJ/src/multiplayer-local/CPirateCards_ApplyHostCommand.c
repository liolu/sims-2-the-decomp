/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 pad[0x50];
    s32 x;
    s32 y;
} Obj;

typedef struct {
    u16 *id;
    Obj *o;
    s32 a;
    s32 b;
    u8 flag;
} ENT;

typedef struct {
    u8 pad[6];
    s8 f6;
    u8 pad7[5];
    s8 fc;
    s8 fd[5];
    u8 pad12[0x32];
} Player;

typedef struct {
    u8 unk_000[0x24];
    u8 deck0[0x34];
    u8 deck1[0x68];
    ENT tbl0[10];
    ENT tbl1[10];
    u8 unk_250[0xa0];
    u8 st0;
    u8 st1;
    u8 f2f2;
    u8 unk_2f3;
    u8 mode;
    u8 f2f5;
    u8 unk_2f6[4];
    u8 f2fa;
    u8 unk_2fb[0xd];
    u8 s308[0x18];
    u8 s320[0x18];
    u8 unk_338[0xa1];
    s8 f3d9;
    u16 tx;
    u16 ty;
    s16 sel;
    s32 dx;
    s32 dy;
} Self;

extern u8 *gState;
extern void *gGame;

s32 WH_IsHost(void);
s32 WH_GetCurrentAid(void);
s32 Game_GetPreviousMenuId(void *, s32);
u8 *Game_GetPreviousMenu(void *, s32);
void Game_OpenMenu(void *, s32, s32, s32, s32, s32);
void WirelessSession_Close(void);
void CPirateCards_DrawCard(Self *, u8 *, ENT *, s32, s32);
void CPirateCards_RefreshDiscardPile(Self *);
void CPirateCards_PlayCards(Self *, ENT *, u8);
void CPirateCards_DiscardCard(Self *, ENT *, u8, s32, s32);
void Text_SetStringParam(u8 *, s32);
void CPirateCards_ShowMessage(Self *, s32);
void CActorSprite_SetPriority(Obj *, s32);

static inline Player *GetPlayer(s32 idx) {
    u8 *g = *(u8 **) (gState + 0x47a4);
    if (idx < 0) {
        idx = WH_GetCurrentAid();
    }
    return (Player *) (g + 0x220 + idx * 0x4c);
}

static inline void Swap(Self *a, u8 i, u8 j) {
    u8 k;
    u8 flag;
    u16 *id;
    Obj *o;

    flag            = a->tbl0[i].flag;
    id              = a->tbl0[i].id;
    o               = a->tbl0[i].o;
    a->tbl0[i].flag = a->tbl0[j].flag;
    a->tbl0[i].id   = a->tbl0[j].id;
    a->tbl0[i].o    = a->tbl0[j].o;
    a->tbl0[j].flag = flag;
    a->tbl0[j].id   = id;
    a->tbl0[j].o    = o;
    for (k = 0; k < 10; k++) {
        a->tbl0[k].flag = 0;
        if (a->tbl0[k].o != NULL) {
            CActorSprite_SetPriority(a->tbl0[k].o, 1);
        }
    }
}

/* Wireless client side (+0x2F4 = 2): applies the received command to the opponent's hand: 1 draw, 2 play, 3
 * discard, 4 swap two cards, 6 quit. */
void CPirateCards_ApplyHostCommand(Self *self) {
    volatile s32 unusedSlots[6];
    u8 command;
    u8 i;
    ENT *hand;
    s32 tmp;

    command = GetPlayer(WH_IsHost())->f6;
    if (command == 6 && ((s8 *) ((GameState *) gState)->wirelessSession)[0x272] == 6) {
        self->f3d9 = 1;
        if (Game_GetPreviousMenuId(gGame, 0) == 2) {
            Game_OpenMenu(gGame, 2, 0, 0xf, *(s32 *) (Game_GetPreviousMenu(gGame, 0) + 8), 0);
            Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
        } else {
            Game_OpenMenu(gGame, 0x18, 0, 0, 0, 0);
            Game_OpenMenu(gGame, 0, 1, 0, 0, 0);
        }
        WirelessSession_Close();
        return;
    }
    if (command == 6) {
        (((GameState *) gState)->wirelessSession)[0x426] = 6;
    }
    if (self->st1 == 0) {
        if (command == 1) {
            if (GetPlayer(WH_IsHost())->fc == 0) {
                CPirateCards_DrawCard(self, self->deck0, self->tbl0, 0, 1);
            } else {
                CPirateCards_DrawCard(self, self->deck1, self->tbl0, 0, 0);
                CPirateCards_RefreshDiscardPile(self);
            }
        } else if (command == 2) {
            self->f2fa = 1;
            if (self->sel != -1) {
                hand = self->tbl1;
                if (self->st1 == 0) {
                    hand = self->tbl0;
                }
                if (hand[self->sel].o != NULL) {
                    tmp                  = hand[self->sel].a;
                    unusedSlots[2]       = tmp;
                    hand[self->sel].o->x = tmp;
                    tmp                  = hand[self->sel].b;
                    unusedSlots[3]       = tmp;
                    hand[self->sel].o->y = tmp;
                    self->sel            = -1;
                }
            }
            self->tx       = 0;
            self->ty       = 0;
            self->sel      = -1;
            tmp            = 0;
            unusedSlots[0] = tmp;
            unusedSlots[4] = tmp;
            self->dx       = tmp;
            unusedSlots[1] = tmp;
            unusedSlots[5] = tmp;
            self->dy       = tmp;
            for (i = 0; i < 5; i++) {
                if (GetPlayer(WH_IsHost())->fd[i] != -1 && self->tbl0[GetPlayer(WH_IsHost())->fd[i]].id != NULL) {
                    self->tbl0[GetPlayer(WH_IsHost())->fd[i]].flag = 1;
                }
            }
            self->f2f5 = GetPlayer(WH_IsHost())->fc;
            CPirateCards_PlayCards(self, self->tbl0, GetPlayer(WH_IsHost())->fd[0]);
        } else if (command == 3) {
            if (GetPlayer(WH_IsHost())->fc != -1) {
                CPirateCards_DiscardCard(self, self->tbl0, GetPlayer(WH_IsHost())->fc, 0, 1);
            }
            self->st1 = 1;
            self->st0 = 0;
            if (self->st1 == 0) {
                Text_SetStringParam(self->s308, 0);
            } else {
                Text_SetStringParam(self->s320, 0);
            }
            CPirateCards_ShowMessage(self, 0x69f);
        } else if (command == 4) {
            u8 x = GetPlayer(WH_IsHost())->fd[0];
            Swap(self, x, GetPlayer(WH_IsHost())->fd[1]);
        }
    } else if (command == 4) {
        u8 x = GetPlayer(WH_IsHost())->fd[0];
        Swap(self, x, GetPlayer(WH_IsHost())->fd[1]);
    }
    self->f2fa = 0;
}
