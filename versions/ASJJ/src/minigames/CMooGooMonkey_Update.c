/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} H16;

typedef struct {
    u16 a, b, c, d;
} Box;

typedef struct Spr {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x14 - 8];
    s32 attr;
    u8 pad18[0x74 - 0x18];
    struct Spr *sub;
    u8 pad78[0x80 - 0x78];
    u8 anim;
    u8 frame;
    u8 dirty;
    u8 pad83[0x8c - 0x83];
    u8 hit;
    u8 pad8d[0x9c - 0x8d];
    u8 who[3];
    u8 count;
} Spr;

typedef struct {
    Spr *a;
    Spr *b;
    Spr *c[4];
    u8 pad18[0x28 - 0x18];
    u8 flags;
    u8 pad29[3];
} Need;

typedef struct {
    s32 text;
    Spr *cards[5];
    s32 name;
    u8 hand[5];
    u8 pick;
    u8 score;
    u8 flags;
    u8 pad24[4];
} Player;

typedef struct {
    u8 pad0[8];
    u32 next;
    s32 step;
    s32 sel;
    u8 pad14[4];
    s32 timer;
    u32 state;
    u8 pad20[0x10];
    Need need[6];
    Player pl[3];
    Spr *board;
    Spr *host;
    Spr *card;
    Spr *title;
    u8 pad1c0[4];
    u8 *deck;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    u8 pad1d8[0x1e4 - 0x1d8];
    u8 pos;
    u8 left;
    u8 cur;
    u8 menu;
    u8 msg;
    u8 rounds;
    u8 mode;
    u8 pad1eb;
    Spr *quit;
    u8 done;
    u8 ask;
    u8 pad1f2[5];
    s8 names[3][0x10];
    s8 count;
} Obj;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 pad1[0x2a - 1];
    u16 x;
    u16 y;
} Touch;

typedef struct {
    u8 pad0[6];
    u16 held;
} Keys;

typedef struct {
    u16 keys;
    u8 pad2[0x2e - 0x22];
    u16 x;
    u16 y;
    s8 btn;
    u8 pad13;
    u8 name[0x4c - 0x14];
} Pad;

typedef struct {
    u8 pad0[0x220];
    Pad pads[4];
} NetPads;

typedef struct {
    u8 pad0[0x420];
    u16 keys;
    u8 pad422[0x42e - 0x422];
    u16 x;
    u16 y;
    s8 btn;
    u8 pad433;
    u8 name[4];
} NetOwn;

typedef struct {
    u8 pad0[0x53];
    u8 name[0x47a4 - 0x53];
    u8 *net;
} Game;

typedef struct {
    void *p;
    u16 h[3];
    u8 b;
    u8 mul;
} Ent;

typedef struct {
    s32 id;
    s32 extra;
} Snd;

typedef struct {
    u8 pad0[4];
    s32 id;
} Scene;

typedef struct {
    u8 pad0[0xda8];
    Scene *cur;
} Mgr;

typedef struct {
    u8 pad0[0xf8];
    s32 snd;
} Audio;

typedef struct {
    u8 pad0[0xa4];
    s32 cur;
} Save;

s32 Stylus_IsInRect(Touch *, Box *, s32, s32);
void Bg_SetScrollYPixels(s32, s32);
void Text_SetLayer(H16);
void Text_SetFont(s32, s32, s32);
void Bg_ClearMapRect(s32, s32, s32, s32, s32);
void Menu_DrawWindowFrame(s32, s32, s32, s32);
u8 *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
void String_Copy(u8 *, u8 *);
s32 WH_GetCurrentAid(void);
void Text_SetLineHeight(s32);
u8 *Text_FormatNumber(s32, u8 *);
s32 Random_GetRange(s32, s32);
void CMooGooMonkey_SetupBoard(Obj *);
void CMooGooMonkey_DrawTutorialPage(Obj *, s32);
void CMooGooMonkey_DrawFirstBetMessage(Obj *);
void CMooGooMonkey_UpdateCpuTurn(Obj *);
void CMooGooMonkey_UpdateHumanTurn(Obj *);
u8 *Mem_AllocZeroed(s32, s32, s32);
void Mem_Free(void *);
void Sound_Play(s32);
void CMooGooMonkey_DrawRoundMessage(Obj *);
void CMooGooMonkey_DrawTurnMessage(Obj *);
s32 CMooGooMonkey_FindLowestMonkey(Obj *);
void CActorSprite_SetAnimation(Spr *, s32, u16, s32);
void CMooGooMonkey_ClearTable(Obj *);
void CActorSprite_SetResource(Spr *, void *);
void Text_SetFirstString(u8 *);
Spr *CMooGooMonkey_CreateEliminationEffect(Obj *);
void CActorSprite_SetText(s32, u8 *);
void CMooGooMonkey_ReplaceMonkeyCards(Obj *, s32);
void CMooGooMonkey_ComputeResults(Obj *);
void CMooGooMonkey_DrawResults(Obj *);
void CMooGooMonkey_UpdateLinkIcon(Obj *, s32);
void Game_OpenMenu(Mgr *, s32, s32, s32, s32, s32);
void Actor_SendMessage(s32, s32, s32, s32);
void WirelessSession_Close(void);
void CMooGooMonkey_DispatchTouch(Obj *);

extern Touch *gStylus;
extern Box data_ov010_021528f0;
extern Box data_ov010_021528f8;
extern u8 data_ov010_02152a00;
extern H16 data_ov010_02152634;
extern Save gLoadSave;
extern Game *gState;
extern u8 data_0213d2b4[][0x30];
extern Keys *gPad;
extern const s32 data_ov010_021528ac;
extern u8 data_ov010_02152a04;
extern Ent gMooGooHelpPages[];
extern u16 data_ov010_02152680;
extern Snd data_ov010_02152798[];
extern u8 data_ov010_02152744[];
extern Mgr *gGame;
extern s32 gScreen;
extern Audio *gWorld;

static inline Pad *PadAt(NetPads *n, s32 i) {
    if (i < 0) {
        i = WH_GetCurrentAid();
    }
    return &n->pads[i];
}

static inline s32 Pressed(s32 i) {
    if (data_ov010_02152a00 == 0 && ((gPad->held & 0x2f0f) || gStylus->b4)) {
        return 1;
    } else if (data_ov010_02152a00 != 0 &&
               (PadAt((NetPads *) gState->net, i)->btn == 1 || (PadAt((NetPads *) gState->net, i)->keys & 0x2f0f))) {
        return 1;
    } else {
        return 0;
    }
}

static inline void ClearBox(Obj *o) {
    Bg_ClearMapRect(0, o->x, o->y, o->w, o->h);
    Bg_ClearMapRect(1, o->x, o->y, o->w, o->h);
}

static inline void ShowMsg(s32 id) {
    Text_SetFont(3, 0, -1);
    Text_SetLineHeight(0xc);
    Bg_ClearMapRect(0, 0, 0, 0x20, 2);
    Text_DrawLine(0xa, 0x80, 2, Text_GetString(id), 1);
}

static inline s32 IsDone(Spr *s) {
    return (s->flags & 0x400000) ? 1 : 0;
}

static inline s32 AllOut(Obj *o) {
    s32 r = 0;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (!(o->pl[i].flags & 4)) {
            break;
        }
    }
    if (i >= 3) {
        r = 1;
    }
    return r;
}

static inline s32 NeedDone(Obj *o) {
    s32 r = 0;
    s32 n = 0;
    s32 i;
    for (i = 0; i < 6; i++) {
        if (o->need[i].flags & 1) {
            n++;
        }
    }
    if (n >= 3) {
        r = 1;
    }
    return r;
}

static inline s32 Next(s32 i) {
    i++;
    if (i > 2) {
        i = 0;
    }
    return i;
}

static inline void PickName1(Obj *o) {
    s32 ok;
    o->pl[1].flags = 1;
    ok             = 0;
    o->pl[1].name  = 0;
    do {
        o->pl[1].name = 0;
        o->pl[1].name = Random_GetRange(0, 0x38) + 0x143;
        if (o->pl[1].name != 0x17b) {
            if (!(o->pl[0].flags & 1) || o->pl[0].name != o->pl[1].name) {
                ok = 1;
            }
        }
    } while (ok == 0);
}

static inline void PickName2(Obj *o) {
    s32 ok;
    u32 k;
    u8 *c;
    s32 v;
    o->pl[2].flags = 1;
    ok             = 0;
    o->pl[2].name  = 0;
    do {
        o->pl[2].name = 0;
        o->pl[2].name = Random_GetRange(0, 0x38) + 0x143;
        v             = o->pl[2].name;
        if (v != 0x17b) {
            for (k = 0, c = (u8 *) o; k < 2; k++) {
                if (!(c[0x15b] & 1) || *(s32 *) (c + 0x150) != v) {
                    ok = 1;
                }
                c += 0x28;
            }
        }
    } while (ok == 0);
}

/* Moogoo Monkey main loop: quit button and confirmation, wireless exchange, then state machine +0x1C (0 to 23)
 * from player choice to final ranking. */
void CMooGooMonkey_Update(Obj *self) {
    s32 flag;
    s32 curPlayer;
    s32 netPlayer;
    u8 i;
    s32 j;

    curPlayer = self->cur;
    flag      = 0;
    if (self->ask == 1) {
        Box yes;
        Box no;
        if (!gStylus->b4) {
            return;
        }
        yes = data_ov010_021528f0;
        no  = data_ov010_021528f8;
        if (Stylus_IsInRect(gStylus, &yes, 0, 0)) {
            self->ask  = 0;
            self->done = 1;
            return;
        }
        if (Stylus_IsInRect(gStylus, &no, 0, 0) == 0) {
            return;
        }
        self->ask = 0;
        self->quit->flags &= ~0x2000000;
        Bg_SetScrollYPixels(0, 0);
        Bg_SetScrollYPixels(1, 0);
        return;
    }
    {
        u8 hit          = self->quit->hit;
        self->quit->hit = 0;
        if (hit) {
            if (data_ov010_02152a00 == 0) {
                self->ask = 1;
                self->quit->flags |= 0x2000000;
                Text_SetLayer(data_ov010_02152634);
                Text_SetFont(3, 0, 0);
                Bg_ClearMapRect(0, 0, 0x20, 0x20, 0x20);
                Bg_ClearMapRect(1, 0, 0x20, 0x20, 0x20);
                Menu_DrawWindowFrame(4, 0x28, 0x18, 6);
                Text_DrawLine(0x25e, 0x80, 0x148, Text_GetString(0xa1d), 1);
                Text_DrawLine(0x23e, 0x60, 0x158, Text_GetString(0x30), 1);
                Text_DrawLine(0x24e, 0xa0, 0x158, Text_GetString(0x31), 1);
                Bg_SetScrollYPixels(0, 0x100);
                Bg_SetScrollYPixels(1, 0x100);
            } else {
                self->done = 1;
            }
        }
    }
    if ((self->mode & 1) && data_ov010_02152a00 == 0) {
        netPlayer = 0;
    } else if (data_ov010_02152a00 != 0) {
        netPlayer = curPlayer;
        String_Copy(gState->net + 0x434, data_0213d2b4[gLoadSave.cur]);
        ((NetOwn *) gState->net)->btn = 0;
        if (gStylus->b2) {
            ((NetOwn *) gState->net)->x   = gStylus->x;
            ((NetOwn *) gState->net)->y   = gStylus->y;
            ((NetOwn *) gState->net)->btn = 2;
        }
        if (gStylus->b4) {
            ((NetOwn *) gState->net)->btn = 1;
        }
        if (gStylus->b5) {
            ((NetOwn *) gState->net)->btn = 3;
        }
        ((NetOwn *) gState->net)->keys = gPad->held;
        for (i = 0; i < self->count; i++) {
            if (self->names[i][0] == 0) {
                for (j = 0; PadAt((NetPads *) gState->net, i), j < data_ov010_021528ac; j++) {
                    Pad *p            = PadAt((NetPads *) gState->net, i);
                    self->names[i][j] = p->name[j];
                }
                self->names[i][j] = 0;
            }
        }
    }
    switch (self->state) {
        case 0: {
            u16 keys = gPad->held;
            if (keys & 1) {
                ClearBox(self);
                self->state = 1;
            } else if (keys & 0x30) {
                u8 buf0[16];
                u8 buf1[16];
                s32 nw;
                s32 old = self->menu;
                if (keys & 0x20) {
                    if (old > 0) {
                        nw = old - 1;
                    } else {
                        nw = 2;
                    }
                } else {
                    if (old < 2) {
                        nw = old + 1;
                    } else {
                        nw = 0;
                    }
                }
                Text_SetFont(3, old == nw ? 3 : 0, -1);
                Text_SetLineHeight(0xc);
                Text_DrawLine(old * 4 + 0x32, old * 0x18 + 0x68, 0x53, Text_FormatNumber(old + 1, buf0), 1);
                Text_SetFont(3, 3, -1);
                Text_SetLineHeight(0xc);
                Text_DrawLine(nw * 4 + 0x32, nw * 0x18 + 0x68, 0x53, Text_FormatNumber(nw + 1, buf1), 1);
                self->menu = nw;
            }
            break;
        }
        case 1:
            if ((self->mode & 1) || data_ov010_02152a00 != 0) {
                if (self->menu == 0) {
                    PickName1(self);
                    PickName2(self);
                } else if (self->menu == 1) {
                    PickName2(self);
                    self->pl[1].name = 0x6df;
                } else {
                    self->pl[1].name = 0x6df;
                    self->pl[2].name = 0x6e0;
                }
                self->pl[0].name = 0x6de;
            } else {
                PickName1(self);
                PickName2(self);
            }
            CMooGooMonkey_SetupBoard(self);
            if (gMooGooHelpPages[data_ov010_02152a04].p != 0 && self->menu == 0 && data_ov010_02152a04 != 0 &&
                data_ov010_02152a00 == 0) {
                self->state = 2;
                self->next  = 4;
            } else {
                self->state = 4;
            }
            break;
        case 2:
            self->host->attr = (self->host->attr & ~0xc00) | 0x800;
            CMooGooMonkey_DrawTutorialPage(self, self->msg);
            self->state = 3;
            break;
        case 3:
            if (Pressed(0)) {
                self->host->attr &= ~0xc00;
                ClearBox(self);
                self->state = self->next;
            }
            break;
        case 4:
            CMooGooMonkey_DrawFirstBetMessage(self);
            if (self->pl[curPlayer].flags & 1) {
                self->timer = 0x1e;
            }
            self->state = 5;
            break;
        case 5:
            if (self->pl[curPlayer].flags & 1) {
                if (self->timer-- == 0) {
                    flag = 1;
                }
            } else {
                if (Pressed(netPlayer)) {
                    flag = 1;
                }
            }
            if (flag) {
                ClearBox(self);
                if (data_ov010_02152a04 == 0 && self->menu == 0 && curPlayer == 0 && data_ov010_02152a00 == 0) {
                    self->state = 2;
                    self->next  = 6;
                } else {
                    self->state = 6;
                }
            }
            break;
        case 6:
            if (self->mode & 4) {
                s32 n;
                self->pl[curPlayer].flags |= 8;
                self->mode &= ~4;
                n = Next(curPlayer);
                if (self->pl[n].flags & 8) {
                    self->state = 7;
                } else {
                    self->cur   = n;
                    self->state = 4;
                }
            } else if (self->pl[curPlayer].flags & 1) {
                CMooGooMonkey_UpdateCpuTurn(self);
            } else {
                CMooGooMonkey_UpdateHumanTurn(self);
            }
            break;
        case 7: {
            u8 *deck;
            u8 *old;
            s32 r;
            u32 last;
            self->cur = Next(curPlayer);
            deck      = Mem_AllocZeroed(self->left, 3, 4);
            for (j = 0; j < self->left; j++) {
                r             = Random_GetRange(0, self->left - j - 1);
                deck[j]       = self->deck[r];
                last          = self->left - j - 1;
                self->deck[r] = self->deck[last];
            }
            old        = self->deck;
            self->deck = deck;
            Mem_Free(old);
            Sound_Play(0x263);
            self->timer = 0x1e;
            Text_SetLayer(data_ov010_02152634);
            ShowMsg(0x6cd);
            self->state = 8;
            break;
        }
        case 8:
            if (self->timer-- == 0) {
                s32 c               = self->cur;
                s32 n               = Next(c);
                s32 m               = Next(n);
                self->board->who[0] = c;
                self->board->who[1] = n;
                self->board->who[2] = m;
                {
                    Spr *b = self->board;
                    if (b->anim != 1) {
                        b->anim = 1;
                        b->dirty |= 1;
                        b->frame = 0;
                    }
                }
                self->board->flags |= 0x10;
                self->board->count = 0;
                Text_SetLayer(data_ov010_02152634);
                ShowMsg(0x6ce);
                self->state = 0x16;
            }
            break;
        case 9:
            CMooGooMonkey_DrawRoundMessage(self);
            self->state = 0xa;
            break;
        case 10:
            if (data_ov010_02152a00 == 0 && ((gPad->held & 0x2f0f) || gStylus->b4)) {
                ClearBox(self);
                self->state = 0xb;
            } else if (data_ov010_02152a00 != 0 &&
                       (PadAt((NetPads *) gState->net, 0)->btn == 1 || (PadAt((NetPads *) gState->net, 0)->keys & 0x2f0f))) {
                ClearBox(self);
                self->state = 0xb;
            }
            break;
        case 11:
            CMooGooMonkey_DrawTurnMessage(self);
            if (self->pl[curPlayer].flags & 1) {
                self->timer = 0x1e;
            }
            self->state = 0xc;
            break;
        case 12: {
            s32 m = curPlayer * 0x28;
            if ((&self->pl[0].flags)[m] & 1) {
                if (self->timer-- == 0) {
                    flag = 1;
                }
            } else if (data_ov010_02152a00 == 0 && ((gPad->held & 0x2f0f) || gStylus->b4)) {
                flag = 1;
            } else if (data_ov010_02152a00 != 0 && (PadAt((NetPads *) gState->net, netPlayer)->btn == 1 ||
                                                    (PadAt((NetPads *) gState->net, netPlayer)->keys & 0x2f0f))) {
                flag = 1;
            }
            if (flag) {
                ClearBox(self);
                self->card->flags |= 0x82;
                if (!(self->mode & 0x10) && data_ov010_02152a04 == 0 && self->menu == 0 && curPlayer == 0 &&
                    data_ov010_02152a00 == 0) {
                    self->state = 2;
                    self->next  = 0xd;
                    self->msg   = 1;
                    self->mode |= 0x10;
                } else {
                    self->state = 0xd;
                }
                if ((self->mode & 1) && !((&self->pl[0].flags)[m] & 1)) {
                    u8 *h = (u8 *) self + m;
                    for (j = 0; j < 5; j++) {
                        if (h[0x154] != 0xff) {
                            self->pl[curPlayer].cards[j]->flags |= 1;
                            if (h[0x154] < 0x30u) {
                                self->pl[curPlayer].cards[j]->sub->flags |= 1;
                            }
                        }
                        h++;
                    }
                }
            }
            break;
        }
        case 13:
            if (CMooGooMonkey_FindLowestMonkey(self)) {
                CActorSprite_SetAnimation(self->need[self->sel].a, data_ov010_02152798[self->sel].id, data_ov010_02152680, 0);
                self->need[self->sel].a->flags |= 0x11;
                self->need[self->sel].flags |= 1;
                self->board->sub->flags |= 0x11;
                Sound_Play(0x25e);
                self->state = 0xe;
                Sound_Play(0x260);
            } else if ((self->mode & 2) && self->state != 2) {
                self->mode &= ~2;
                self->state = 0xb;
            } else if (AllOut(self) && self->step != 8 && self->state != 2) {
                self->state = 0x14;
                self->timer = 0x1e;
                Text_SetLayer(data_ov010_02152634);
                ShowMsg(0x6d3);
                CMooGooMonkey_ClearTable(self);
                CActorSprite_SetResource(self->board->sub, data_ov010_02152744);
                self->board->sub->flags |= 0x200011;
                self->mode |= 8;
            } else if (self->state != 2) {
                if (!(self->pl[curPlayer].flags & 4)) {
                    if (self->pl[curPlayer].flags & 1) {
                        CMooGooMonkey_UpdateCpuTurn(self);
                    } else {
                        CMooGooMonkey_UpdateHumanTurn(self);
                    }
                } else {
                    s32 c = self->cur;
                    u8 *name;
                    s32 n;
                    s32 k;
                    Text_SetLayer(data_ov010_02152634);
                    Text_SetFont(3, 0, -1);
                    Text_SetLineHeight(0xc);
                    Bg_ClearMapRect(0, 0, 0, 0x20, 2);
                    if (!(self->pl[c].flags & 1)) {
                        if (self->mode & 1) {
                            name = Text_GetString(self->pl[c].name);
                        } else if (data_ov010_02152a00 != 0) {
                            name = (u8 *) self->names[c];
                        } else {
                            name = gState->name;
                        }
                    } else {
                        name = Text_GetString(self->pl[c].name);
                    }
                    Text_SetFirstString(name);
                    Text_DrawLine(0xa, 0x80, 2, Text_GetString(0x6d1), 1);
                    self->timer = 0x3c;
                    self->state = 0x17;
                    for (k = 0; k < 5; k++) {
                        if ((self->mode & 1) && !(self->pl[curPlayer].flags & 1)) {
                            self->pl[curPlayer].cards[k]->flags &= ~1;
                            self->pl[curPlayer].cards[k]->sub->flags &= ~1;
                        }
                    }
                    n = curPlayer + 1;
                    if (n > 2) {
                        n = 0;
                    }
                    self->mode |= 2;
                    self->cur  = n;
                    self->step = 0;
                }
            }
            break;
        case 14:
            if (IsDone(self->need[self->sel].a)) {
                self->card  = CMooGooMonkey_CreateEliminationEffect(self);
                self->state = 0xf;
            }
            break;
        case 15:
            if (IsDone(self->card)) {
                self->card->flags &= ~0x10;
                self->card->sub->flags &= ~0x10;
                self->need[self->sel].a->flags &= ~1;
                self->need[self->sel].b->flags &= ~1;
                self->need[self->sel].b->sub->flags &= ~1;
                for (j = 0; j < 4; j++) {
                    self->need[self->sel].c[j]->flags &= ~1;
                }
                self->timer = 0x1e;
                self->state = 0x10;
            }
            break;
        case 16:
            if (self->timer-- == 0) {
                u8 buf[16];
                s32 k;
                self->card->flags |= 0x82;
                self->card->sub->flags |= 0x82;
                self->card->sub = 0;
                self->card      = 0;
                CMooGooMonkey_ClearTable(self);
                Text_SetFont(3, 0xc, 0);
                for (k = 0; k < 3; k++) {
                    CActorSprite_SetText(self->pl[k].text, Text_FormatNumber(self->pl[k].score, buf));
                }
                self->board->sub->flags &= ~0x11;
                if (NeedDone(self) == 0) {
                    self->state = 0x11;
                } else {
                    self->state = 0x15;
                    self->timer = 0x1e;
                    Text_SetLayer(data_ov010_02152634);
                    ShowMsg(0x6d2);
                }
            }
            break;
        case 17: {
            s32 hi;
            s32 k;
            s32 lo;
            lo = self->sel * 8;
            hi = lo + 7;
            for (k = self->pos; k < self->left; k++) {
                if (self->deck[k] >= lo && self->deck[k] <= hi) {
                    do {
                        self->left--;
                    } while (self->deck[self->left] >= lo && self->deck[self->left] <= hi && k < self->left);
                    self->deck[k] = self->deck[self->left];
                }
            }
            CMooGooMonkey_ReplaceMonkeyCards(self, self->sel);
            self->mode &= ~2;
            if (self->rounds < 3u && data_ov010_02152a04 == 0 && self->menu == 0 && data_ov010_02152a00 == 0) {
                self->state = 2;
                self->next  = 9;
                if (self->rounds == 1) {
                    self->msg = 4;
                } else {
                    self->msg = 5;
                }
            } else {
                self->state = 9;
            }
            break;
        }
        case 18:
            if (self->timer-- == 0) {
                self->state = 0x13;
                CMooGooMonkey_ComputeResults(self);
                CMooGooMonkey_DrawResults(self);
            }
            break;
        case 19:
            if (Pressed(0)) {
                self->done = 1;
                if (self->deck != 0) {
                    Mem_Free(self->deck);
                    self->deck = 0;
                }
            }
            break;
        case 20:
            if (self->timer-- == 0) {
                self->state = 0x15;
                self->timer = 0x1e;
                self->board->sub->flags &= ~0x11;
            }
            break;
        case 21:
            if (self->timer-- == 0) {
                self->state = 0x12;
                self->timer = 5;
                self->host->flags &= ~1;
                self->title->flags &= ~1;
            }
            break;
        case 23:
            if (self->timer-- == 0) {
                self->state = 0xd;
            }
            break;
        case 22:
            break;
    }
    if (data_ov010_02152a00 != 0) {
        CMooGooMonkey_UpdateLinkIcon(self, 0);
    }
    if (self->done) {
        if (data_ov010_02152a00 == 0) {
            if ((gGame->cur ? gGame->cur->id : 0x32) == 2) {
                Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                Actor_SendMessage(gWorld->snd, 2, 0, 0);
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
            } else {
                Game_OpenMenu(gGame, 5, 1, 0, 0, 0);
            }
        } else {
            Game_OpenMenu(gGame, 0x18, 0, 0, 0, 0);
            Game_OpenMenu(gGame, 0, 1, 0, 0, 0);
        }
        WirelessSession_Close();
        return;
    }
    CMooGooMonkey_DispatchTouch(self);
}
