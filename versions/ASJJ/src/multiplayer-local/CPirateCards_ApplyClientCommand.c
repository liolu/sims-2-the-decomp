/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 unk_00[0x50];
    s32 x;
    s32 y;
} Obj;

typedef struct {
    u16 *id;
    Obj *o;
    s32 a;
    s32 b;
    u8 c;
} ENT;

typedef struct {
    u8 unk_000[0x24];
    u8 src0[0x34];
    u8 src1[0x68];
    ENT tbl0[10];
    ENT tbl1[10];
    u8 unk_250[0xa0];
    u8 st0;
    u8 st1;
    u8 unk_2f2[3];
    u8 f2f5;
    u8 unk_2f6[4];
    u8 f2fa;
    u8 unk_2fb[0xd];
    u8 name0[0x18];
    u8 name1[0xb9];
    s8 f3d9;
    u16 tx;
    u16 ty;
    s16 sel;
    s32 dx;
    s32 dy;
} Self;

typedef struct {
    u8 unk_00[6];
    s8 cmd;
    u8 unk_07[5];
    s8 card;
    s8 sel[0xd];
    u8 unk_12[0x32];
} Player;

typedef struct {
    u8 unk_000[0x220];
    Player pl[2];
    u8 unk_2a8[0x16e];
    u8 f426;
} Net;

extern u8 *gState;
extern s32 gGame;

s32 Game_GetPreviousMenuId(s32, s32);
s32 *Game_GetPreviousMenu(s32, s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
void WirelessSession_Close(void);
void CPirateCards_DrawCard(Self *, u8 *, ENT *, s32, u8);
void CPirateCards_RefreshDiscardPile(Self *);
s32 WH_IsHost(void);
s32 WH_GetCurrentAid(void);
void CPirateCards_PlayCards(Self *, ENT *, u8);
void CPirateCards_DiscardCard(Self *, ENT *, u8, s32, u8);
void Text_SetStringParam(u8 *, s32);
void CPirateCards_ShowMessage(Self *, s32);
void CActorSprite_SetPriority(Obj *, s32);

static inline Player *GetPlayer(s32 idx) {
    Net *g = *(Net **) (gState + 0x47a4);
    if (idx < 0) {
        idx = WH_GetCurrentAid();
    }
    return &g->pl[idx];
}

static inline void Swap(Self *a, u8 y, u8 x) {
    u16 *id;
    Obj *o;
    u8 c;
    u8 i;

    c             = a->tbl1[x].c;
    id            = a->tbl1[x].id;
    o             = a->tbl1[x].o;
    a->tbl1[x].c  = a->tbl1[y].c;
    a->tbl1[x].id = a->tbl1[y].id;
    a->tbl1[x].o  = a->tbl1[y].o;
    a->tbl1[y].c  = c;
    a->tbl1[y].id = id;
    a->tbl1[y].o  = o;
    for (i = 0; i < 10; i++) {
        a->tbl1[i].c = 0;
        if (a->tbl1[i].o != NULL) {
            CActorSprite_SetPriority(a->tbl1[i].o, 1);
        }
    }
}

/* Wireless host side (+0x2F4 = 1): applies player 1's command to hand +0x188: 1 draw, 2 play, 3 discard, 4 swap, 6
 * quit. */
void CPirateCards_ApplyClientCommand(Self *self) {
    volatile s32 unusedSlots[6]; /* volatile: frame slots the target stores and never reads */
    Net *session;
    u8 command;
    u8 st1;
    u8 i;
    s32 tmp;
    ENT *hand;

    session = (Net *) ((GameState *) gState)->wirelessSession;
    command = session->pl[1].cmd;
    if (command == 6 && session->pl[0].cmd == 6) {
        self->f3d9 = 1;
        if (Game_GetPreviousMenuId(gGame, 0) == 2) {
            Game_OpenMenu(gGame, 2, 0, 0xf, Game_GetPreviousMenu(gGame, 0)[2], 0);
            Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
        } else {
            Game_OpenMenu(gGame, 0x18, 0, 0, 0, 0);
            Game_OpenMenu(gGame, 0, 1, 0, 0, 0);
        }
        WirelessSession_Close();
        return;
    }
    if (command == 6) {
        session->f426 = 6;
    }
    st1 = self->st1;
    if (st1 == 1) {
        if (command == 1) {
            if (((Net *) ((GameState *) gState)->wirelessSession)->pl[1].card == 0) {
                CPirateCards_DrawCard(self, self->src0, self->tbl1, 0, 1);
            } else {
                CPirateCards_DrawCard(self, self->src1, self->tbl1, 0, 0);
                CPirateCards_RefreshDiscardPile(self);
            }
        } else if (command == 2) {
            if (self->sel != -1) {
                hand = self->tbl1;
                if (st1 == 0) {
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
            self->f2fa     = 1;
            for (i = 0; i < 5; i++) {
                if (((s8 *) GetPlayer(WH_IsHost()) + i)[0xd] != -1 &&
                    self->tbl1[((s8 *) GetPlayer(WH_IsHost()) + i)[0xd]].id != NULL) {
                    self->tbl1[((s8 *) GetPlayer(WH_IsHost()) + i)[0xd]].c = 1;
                }
            }
            self->f2f5 = GetPlayer(WH_IsHost())->card;
            CPirateCards_PlayCards(self, self->tbl1, GetPlayer(WH_IsHost())->sel[0]);
        } else if (command == 3) {
            if (GetPlayer(WH_IsHost())->card != -1) {
                CPirateCards_DiscardCard(self, self->tbl1, GetPlayer(WH_IsHost())->card, 0, 1);
            }
            self->st1 = 0;
            self->st0 = 0;
            if (self->st1 == 0) {
                Text_SetStringParam(self->name0, 0);
            } else {
                Text_SetStringParam(self->name1, 0);
            }
            CPirateCards_ShowMessage(self, 0x69f);
        } else if (command == 4) {
            Swap(self, GetPlayer(WH_IsHost())->sel[1], GetPlayer(WH_IsHost())->sel[0]);
        }
    } else if (command == 4) {
        Swap(self, GetPlayer(WH_IsHost())->sel[1], GetPlayer(WH_IsHost())->sel[0]);
    }
    self->f2fa = 0;
}
