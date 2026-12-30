/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef enum {
    K12C = 0x12c000
} E12C;
typedef enum {
    K28 = 0x28000
} E28;
typedef enum {
    K30 = 0x30000
} E30;

typedef struct {
    u8 f0;
    u8 unk_01[0x29];
    u16 h2a;
    u16 h2c;
} GS;

typedef struct {
    s32 w0;
    s32 w4;
} W2;

typedef struct Obj Obj;
typedef struct {
    void (*f0)(Obj *);
    void (*f4)(Obj *);
} ObjVt;
struct Obj {
    ObjVt *vt;
    u8 unk_04[0x4c];
    s32 x;
    s32 y;
    u8 unk_58[0xc];
    s32 v;
};

typedef struct {
    u16 *id;
    Obj *o;
    s32 a;
    s32 b;
    s32 c;
} ENT;

typedef struct {
    s32 total;
    s32 in;
    s32 out;
    u8 flag;
} Money;

typedef struct {
    u8 unk_000[0xc0];
    ENT tbl0[10];
    ENT tbl1[10];
    u8 unk_250[0x74];
    s8 name[5];
    u8 unk_2c9[3];
    s32 score0;
    s32 score1;
    u8 unk_2d4[0x1b];
    s8 f2ef;
    u8 st0;
    u8 st1;
    u8 f2f2;
    u8 unk_2f3;
    u8 mode;
    u8 f2f5;
    u8 f2f6;
    u8 unk_2f7[0xe];
    u8 f305;
    u8 f306;
    u8 f307;
    u8 unk_308[0x68];
    W2 *w370;
    u8 unk_374[0xc];
    Obj *o380;
    u8 unk_384[0x24];
    Obj *o3a8;
    u8 unk_3ac[0x10];
    W2 *w3bc;
    u8 unk_3c0[4];
    W2 *w3c4;
    u8 unk_3c8[0xc];
    u8 f3d4;
    u8 unk_3d5;
    u8 f3d6;
    u8 unk_3d7[2];
    s8 f3d9;
    u16 tx;
    u16 ty;
    s16 sel;
    s32 dx;
    s32 dy;
} Self;

extern GS *gStylus;
extern GameState *gState;
extern u8 gLoadSave[];
extern u8 data_0213d2b4[];
extern void (*gPirateStates[])(void);
extern s32 gScreen;

void String_Copy(u8 *, u8 *);
void CPirateCards_ApplyClientCommand(Self *);
void CPirateCards_ApplyHostCommand(Self *);
void CPirateCards_UpdateHelpMode(Self *);
void CPirateCards_ResetHands(Self *);
void CPirateCards_UpdateHandSprites(Self *);
void CPirateCards_DrawPlayerNames(Self *);
void CPirateCards_UpdateHud(Self *);
void CActorSprite_SetPriority(Obj *, s32);
s32 CPirateCards_SwapCards(Self *, s32, s32, ENT *, s32);
void CPirateCards_StartRound(Self *);
void Text_SetStringParam(u8 *, s32);
void CPirateCards_ShowMessage(Self *, s32);
s32 Npc_HasQuest(void *, s32, s32);
void CPirateCards_UpdateMessage(Self *);

typedef struct {
    s32 v[36];
} Frame;

static inline void AddMoney(Money *m, s32 n) {
    m->total += n;
    if (m->total > 999999) {
        m->total = 999999;
    } else if (m->total < 0) {
        m->total = 0;
    }
    if (n > 0) {
        m->flag = 1;
        m->in += n;
        if (m->in > 999999 || m->in < 0) {
            m->in = 999999;
        }
    } else {
        m->out -= n;
        if (m->out > 999999 || m->out < 0) {
            m->out = 999999;
        }
    }
}

/* Game loop: wireless commands, help, state +0x2F0, card dragging, end of round and victory at 200 points; prize =
 * score gap x 4, doubled if message 0x866 is active. */
void CPirateCards_UpdateGame(Self *self) {
    s32 quitTouched;
    volatile Frame fr; /* volatile: frame slots the target stores and never reads */
    u8 prevPhase;
    u8 prevPlayer;
    ENT *touchHand;
    u8 i;
    u8 j;
    u8 m;
    Obj *o;
    volatile Obj *vo; /* volatile: target reloads the fields */
    s32 e;
    s32 sx;
    s32 sy;
    ENT *dragHand;
    ENT *card;
    E12C e12c;
    u16 prize;

    prevPhase  = self->st0;
    prevPlayer = self->st1;
    if (self->mode != 0) {
        (gState->wirelessSession)[0x426] = 0;
        (gState->wirelessSession)[0x42c] = 0;
        String_Copy(gState->wirelessSession + 0x434, data_0213d2b4 + *(s32 *) (gLoadSave + 0xa4) * 0x30);
        if (self->mode == 1) {
            CPirateCards_ApplyClientCommand(self);
        } else if (self->mode == 2) {
            CPirateCards_ApplyHostCommand(self);
        }
        if (self->f3d9 == 1) {
            u8 *p = gState->wirelessSession;
            if (p != NULL) {
                p[0x426] = 6;
            }
            return;
        }
    }
    quitTouched = 0;
    {
        GS *g = gStylus;
        if (((u32) (g->f0 << 27) >> 31) != 0 && self->f306 == 0) {
            u32 x = (u8) g->h2a;
            u32 y = (u8) g->h2c;
            if (x >= 0x9a && x <= 0xca && y >= 0x24 && y <= 0x3c) {
                quitTouched = 1;
            }
        }
    }
    CPirateCards_UpdateHelpMode(self);
    if (self->f305 == 0) {
        gPirateStates[self->st0]();
    } else {
        o = self->o380;
        if (o != NULL) {
            e        = o->v;
            fr.v[24] = e;
            o->y     = o->y + e;
            e        = -0x30000;
            fr.v[9]  = e;
            fr.v[25] = e;
            o        = self->o380;
            if (o->y <= e) {
                if (o != NULL) {
                    o->vt->f4(o);
                }
                self->o380 = NULL;
                self->f305 = 0;
                if (self->mode != 0) {
                    (gState->wirelessSession)[0x426] = self->f2f6;
                    for (j = 0; j < 5; j++) {
                        (gState->wirelessSession + j)[0x42d] = self->name[j];
                    }
                    (gState->wirelessSession)[0x42c] = self->f2f5;
                }
            }
        }
    }
    if (prevPhase != self->st0) {
        CPirateCards_ResetHands(self);
    } else if (self->st0 == 1) {
        if (((self->st1 == 0 || self->f2f2 == 1) && self->mode == 0) || (self->st1 == 0 && self->mode == 1) ||
            (self->st1 == 1 && self->mode == 2)) {
            self->w370->w4 |= 1;
        } else {
            self->w370->w4 &= ~1;
        }
    } else {
        self->w370->w4 &= ~1;
    }
    if (prevPlayer != self->st1) {
        CPirateCards_UpdateHandSprites(self);
    }
    o = self->o3a8;
    if (o != NULL) {
        e        = o->v;
        fr.v[10] = e;
        o->y     = o->y + e;
        e12c     = K12C;
        fr.v[0]  = e12c;
        fr.v[11] = e12c;
        o        = self->o3a8;
        if (o->y > e12c) {
            if (o != NULL) {
                o->vt->f4(o);
            }
            self->o3a8 = NULL;
        }
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    if (self->f3d4 != 0) {
        CPirateCards_DrawPlayerNames(self);
    }
    CPirateCards_UpdateHud(self);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    m = self->mode;
    if (m != 0) {
        u8 s = self->st1;
        if ((s == 0 && m == 2) || (s == 1 && m == 1)) {
            if (((u32) (gStylus->f0 << 27) >> 31) != 0 && self->f306 == 0) {
                self->tx  = gStylus->h2a;
                self->ty  = gStylus->h2c;
                self->sel = -1;
                touchHand = self->tbl1;
                if (self->st1 == 1) {
                    touchHand = self->tbl0;
                }
                for (i = 0; i < 10; i++) {
                    card = &touchHand[i];
                    if (card->id != 0 && card->o != NULL) {
                        CActorSprite_SetPriority(card->o, 1);
                        vo       = card->o;
                        e        = vo->x;
                        fr.v[12] = e;
                        sx       = self->tx << 12;
                        if (sx >= e) {
                            e        = vo->y;
                            fr.v[13] = e;
                            sy       = self->ty << 12;
                            if (sy >= e) {
                                E28 k28  = K28;
                                fr.v[2]  = k28;
                                fr.v[26] = k28;
                                e        = vo->x + k28;
                                fr.v[1]  = e;
                                fr.v[14] = e;
                                if (sx <= e) {
                                    E30 k30  = K30;
                                    fr.v[4]  = k30;
                                    fr.v[27] = k30;
                                    e        = vo->y + k30;
                                    fr.v[3]  = e;
                                    fr.v[15] = e;
                                    if (sy <= e) {
                                        self->sel = i;
                                        CActorSprite_SetPriority(card->o, 0);
                                    }
                                }
                            }
                        }
                    }
                }
                if (self->sel != -1) {
                    e        = touchHand[self->sel].o->x;
                    fr.v[28] = e;
                    e        = (self->tx << 12) - e;
                    fr.v[5]  = e;
                    fr.v[16] = e;
                    self->dx = e;
                    e        = touchHand[self->sel].o->y;
                    fr.v[29] = e;
                    e        = (self->ty << 12) - e;
                    fr.v[6]  = e;
                    fr.v[17] = e;
                    self->dy = e;
                }
            }
            if (((u32) (gStylus->f0 << 29) >> 31) != 0 && self->f306 == 0 && self->sel != -1) {
                dragHand = self->tbl1;
                if (self->st1 == 1) {
                    dragHand = self->tbl0;
                }
                self->tx                 = gStylus->h2a;
                self->ty                 = gStylus->h2c;
                e                        = self->dx;
                fr.v[30]                 = e;
                e                        = (self->tx << 12) - e;
                fr.v[7]                  = e;
                fr.v[18]                 = e;
                dragHand[self->sel].o->x = e;
                e                        = self->dy;
                fr.v[31]                 = e;
                e                        = (self->ty << 12) - e;
                fr.v[8]                  = e;
                fr.v[19]                 = e;
                dragHand[self->sel].o->y = e;
            }
            if (((u32) (gStylus->f0 << 26) >> 31) != 0 && self->f306 == 0 && self->sel != -1) {
                dragHand = self->tbl1;
                if (self->st1 == 1) {
                    dragHand = self->tbl0;
                }
                e                        = dragHand[self->sel].a;
                fr.v[20]                 = e;
                dragHand[self->sel].o->x = e;
                e                        = dragHand[self->sel].b;
                fr.v[21]                 = e;
                dragHand[self->sel].o->y = e;
                CPirateCards_SwapCards(self, self->tx, self->ty, dragHand, self->sel);
                self->sel = -1;
            }
        } else {
            if (self->sel != -1) {
                dragHand = self->tbl1;
                if (s == 0) {
                    dragHand = self->tbl0;
                }
                if (dragHand[self->sel].o != NULL) {
                    e                        = dragHand[self->sel].a;
                    fr.v[32]                 = e;
                    dragHand[self->sel].o->x = e;
                    e                        = dragHand[self->sel].b;
                    fr.v[33]                 = e;
                    dragHand[self->sel].o->y = e;
                    self->sel                = -1;
                }
            }
            self->tx  = 0;
            self->ty  = 0;
            self->sel = -1;
            e         = 0;
            fr.v[22]  = e;
            fr.v[34]  = e;
            self->dx  = e;
            fr.v[23]  = e;
            fr.v[35]  = e;
            self->dy  = e;
        }
    }
    if (self->f2ef != 2) {
        if (self->mode == 0) {
            CPirateCards_StartRound(self);
        } else if (((s8 *) gState->wirelessSession)[0x426] == 0) {
            CPirateCards_StartRound(self);
        }
    }
    if ((self->score0 >= 200 || self->score1 >= 200 || quitTouched != 0) && self->f307 == 0) {
        self->f3d6 = 0;
        if (self->score0 >= 200) {
            Text_SetStringParam((u8 *) self + 0x308, 0);
            CPirateCards_ShowMessage(self, 0xa1e);
            if (self->f2f2 == 0) {
                prize = (u16) (self->score0 - self->score1) * 4;
                if (Npc_HasQuest(gState->npcs, 0x866, -1) != 0) {
                    prize *= 2;
                }
                AddMoney((Money *) &gState->money, prize);
            }
        } else if (self->score1 >= 200) {
            Text_SetStringParam((u8 *) self + 0x320, 0);
            CPirateCards_ShowMessage(self, 0xa1e);
        } else {
            CPirateCards_ShowMessage(self, 0xa1d);
            self->f3d6 = 1;
            self->w3bc->w4 |= 1;
            self->w3c4->w4 |= 1;
        }
        self->f307 = 1;
    }
    CPirateCards_UpdateMessage(self);
}
