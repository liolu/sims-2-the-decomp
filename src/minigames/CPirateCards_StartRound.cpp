/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
};

struct Tile {
    u16 id;
};

struct Spr {
    virtual void f0();
    virtual void f1();
};

struct List {
    virtual void f0();
    virtual void f1();
    virtual void f2(Tile *t);
    virtual void f3(Tile *t);
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    u8 pad4[0x30];
};

struct Item {
    Tile *type;
    Spr *obj;
    Vec2 pos;
    u8 sel;
    u8 pad11[3];
};

struct O {
    u8 pad0[0x24];
    List deck;
    List hand0;
    List hand1;
    Item own[10];
    Item other[10];
    u8 pad250[0x74];
    u8 f2c4[5];
    u8 pad2c9[3];
    s32 score[2];
    u8 pad2d4[8];
    s32 f2dc;
    s32 f2e0;
    s32 f2e4;
    s32 f2e8;
    u8 pad2ec[3];
    s8 f2ef;
    u8 f2f0;
    u8 f2f1;
    u8 f2f2;
    u8 pad2f3;
    u8 f2f4;
    u8 pad2f5[6];
    u8 f2fb;
    u8 f2fc[8];
    u8 pad304;
    u8 f305;
    u8 pad306[0x5a];
    Spr *s360;
    u8 pad364[0x40];
    Spr *f3a4;
    Spr *f3a8;
    u8 pad3ac[0x2e];
    s16 f3da;
    s16 f3dc;
    s16 f3de;
    Vec2 f3e0;
};

extern "C" {
void CPirateCards_DiscardCard(O *, Item *, s32, s32, u8);
u16 CListManager_GetCount(List *);
Tile **CListManager_GetHead(List *);
void CPirateCards_InitHands(O *);
u16 Wireless_GetSharedSeed(void);
void Wireless_SetSharedSeed(u16);
void Random_SetSeed(u32);
void CPirateCards_ShuffleDeck(O *);
void CPirateCards_DealHands(O *);
char *Text_GetString(s32);
void CActorSprite_SetText(Spr *, char *);
void CActorSprite_CenterTextAt(Spr *, s32, s32);
extern s32 gScreen;
extern s32 gPirateStatusTexts[];

static inline void Release(Spr *p) {
    if (p != NULL) {
        p->f1();
    }
}

/* New round: gives the chest to the winner, puts all cards back in the deck, shuffles, deals and goes to state 7. */
void CPirateCards_StartRound(O *self) {
    u8 i;
    Tile *t;

    self->f3da   = 0;
    self->f3dc   = 0;
    self->f3de   = -1;
    self->f3e0.x = Fx32(0);
    self->f3e0.y = Fx32(0);
    if (self->f2ef < 2 && self->f2ef >= 0) {
        self->score[self->f2ef] += self->f2e4;
        self->f2e4 = 0;
    }
    for (i = 0; i < 10; i++) {
        if (self->own[i].type != NULL) {
            CPirateCards_DiscardCard(self, self->own, i, 1, 0);
        }
        if (self->other[i].type != NULL) {
            CPirateCards_DiscardCard(self, self->other, i, 1, 0);
        }
    }
    for (i = 0; i < 5; i++) {
        self->f2c4[i] = 0;
    }
    if (self->f3a4 != NULL) {
        Release(self->f3a4);
        self->f3a4 = 0;
    }
    while (CListManager_GetCount(&self->hand0) != 0) {
        t = *CListManager_GetHead(&self->hand0);
        self->deck.f2(t);
        self->hand0.f3(t);
    }
    self->hand0.f7();
    while (CListManager_GetCount(&self->hand1) != 0) {
        t = *CListManager_GetHead(&self->hand1);
        self->deck.f2(t);
        self->hand1.f3(t);
    }
    self->hand1.f7();
    CPirateCards_InitHands(self);
    if (self->f2f4 != 0) {
        Wireless_SetSharedSeed(Wireless_GetSharedSeed() + 1);
        Random_SetSeed(Wireless_GetSharedSeed());
        CPirateCards_ShuffleDeck(self);
    } else {
        CPirateCards_ShuffleDeck(self);
    }
    CPirateCards_DealHands(self);
    for (i = 0; i < 8; i++) {
        self->f2fc[i] = 0;
    }
    if (self->f2ef == 0) {
        self->f2f1 = 1;
    } else {
        self->f2f1 = 0;
    }
    self->f2f0 = 7;
    self->f2ef = 2;
    self->f2fb = 0;
    self->f2e0 = -1;
    self->f2dc = -1;
    self->f305 = 0;
    self->f2e8 = 10;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    if ((self->f2f1 == 1 && self->f2f4 == 1) || (self->f2f1 == 0 && self->f2f4 == 2)) {
        CActorSprite_SetText(self->s360, Text_GetString(gPirateStatusTexts[9]));
    } else {
        CActorSprite_SetText(self->s360, Text_GetString(gPirateStatusTexts[self->f2f0]));
    }
    CActorSprite_CenterTextAt(self->s360, 0x80, 0x16);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    if (self->f3a8 != NULL) {
        Release(self->f3a8);
        self->f3a8 = 0;
    }
}
}
