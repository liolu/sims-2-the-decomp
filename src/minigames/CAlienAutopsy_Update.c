/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 x;
    u16 y;
} Pt;

typedef struct {
    u8 flags;
    u8 pad[0x29];
    Pt p;
} Touch;

typedef struct {
    u8 pad[4];
    s32 mode;
} Scene;

typedef struct {
    u8 pad[0xda8];
    Scene *scene;
} Game;

typedef struct {
    u8 pad[0xf8];
    u8 *obj;
} Snd;

typedef struct {
    u8 pad[6];
    u16 keys;
} Pad;

typedef struct {
    s32 money;
    s32 earned;
    s32 spent;
    u8 flag;
} Money;

typedef struct {
    u8 *model;
    void *pal;
    s32 f8;
    u16 t;
    u8 id;
    u8 pad;
} Ent;

typedef struct {
    u8 pad0[0x24];
    s32 **x24;
    Ent ent[3];
    u8 pad58[0xc9ec - 0x58];
    s32 c9ec;
    s32 c9f0;
    u8 c9f4;
    u8 c9f5;
    u8 c9f6;
    u8 c9f7;
    u8 padc9f8[0xc9fd - 0xc9f8];
    u8 c9fd[2];
    u8 padc9ff;
    u8 ca00;
    u8 padca01[0xca0e - 0xca01];
    u8 ca0e;
    u8 ca0f;
    u8 ca10;
} Obj;

extern Pad *gPad;
extern Game *gGame;
extern Snd *gWorld;
extern Touch *gStylus;
extern u8 *gState;
extern u8 data_ov000_0214e9bc[];

void CControllerManager_SendMessage(u8 *, s32, s32, s32);
void Game_OpenMenu(Game *, s32, s32, s32, s32, s32);
void CAlienAutopsy_UpdateLaser(Obj *);
void CAlienAutopsy_UpdateOrganGrab(Obj *);
void CAlienAutopsy_UpdateTweezers(Obj *);
void CAlienAutopsy_UpdateLayerChange(Obj *);
void Screen_SetBlendAlpha(u16, u16);
void CAlienAutopsy_UpdateTearInput(Obj *);
void CAlienAutopsy_UpdateTear(Obj *);
void CAlienAutopsy_UpdateOrganDecay(Obj *);
void CActorSprite_SetFrame(s32, s32);
void CAlienAutopsy_UpdateParasites(Obj *);
void Screen_SetBlendPlanes(s32, s32);
s32 Stylus_FindRect(Touch *, Pt, void *, s32, s32 *);
void CAlienAutopsy_SetButtonState(Obj *, s32, s32);
void Sound_Play(s32);

/* Autopsy loop by state +0xC9F4 (0 laser, 1 organ grab, 2 tweezers, 3 to 6 transition); after the second layer,
 * adds the earnings to the money. */
void CAlienAutopsy_Update(Obj *self) {
    Scene *menu;
    s32 menuId;
    u8 *player;
    u8 v;
    s32 blendStep;
    s32 i;
    s32 allRemoved;
    s32 j;
    Ent *e;
    Money *wallet;
    s32 d;
    GameState *state;
    Touch *stylus;
    s32 hitButton;
    Pt touchPos;

    if (gPad->keys & 0xa) {
        menu = gGame->scene;
        if (menu != 0) {
            menuId = menu->mode;
        } else {
            menuId = 0x32;
        }
        if (menuId == 2) {
            player = gWorld->obj;
            if (player != 0) {
                CControllerManager_SendMessage(player + 0x128, 2, 0, 2);
            }
            Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
        } else {
            Game_OpenMenu(gGame, 0x18, 0, 0, 0, 0);
            Game_OpenMenu(gGame, 0, 1, 0, 0, 0);
        }
    }
    self->ca00 = 0;
    switch (self->c9f4) {
        case 0:
            CAlienAutopsy_UpdateLaser(self);
            break;
        case 1:
            CAlienAutopsy_UpdateOrganGrab(self);
            break;
        case 2:
            CAlienAutopsy_UpdateTweezers(self);
            break;
        case 3:
            CAlienAutopsy_UpdateLayerChange(self);
            break;
        case 4:
            if (self->ca10 == 0) {
                self->c9f4 = 5;
            } else {
                self->ca10 -= 2;
                blendStep = self->ca10 >> 5;
                Screen_SetBlendAlpha(blendStep + 12, 4 - blendStep);
            }
            break;
        case 5:
            CAlienAutopsy_UpdateTearInput(self);
            break;
        case 6:
            CAlienAutopsy_UpdateTear(self);
            break;
    }
    CAlienAutopsy_UpdateOrganDecay(self);
    for (i = 0; i < 2; i++) {
        u8 *base    = (u8 *) self + i;
        u8 v        = base[0xc9fd];
        u8 *counter = base + 0xc9fd;
        if (v != 0) {
            *counter = v - 1;
            if (*counter == 0) {
                CActorSprite_SetFrame((*self->x24)[(u32) (i + 3)], 0);
            }
        }
    }
    CAlienAutopsy_UpdateParasites(self);
    if (self->c9f4 <= 2 && (((u32) (gStylus->flags << 29)) >> 31) == 0) {
        allRemoved = 1;
        for (j = 0; j < 3; j++) {
            if (self->ent[j].id != 5 && self->ent[j].t < 0xa00) {
                allRemoved = 0;
            }
        }
        if (allRemoved == 1) {
            if (self->c9f6 == 0) {
                self->c9f4 = 3;
                self->c9f5 = 0;
                self->c9f0 = 5000;
                self->ca0e = 0x14;
                self->ca0f = 0x80;
                Screen_SetBlendPlanes(2, 0x1c);
                Screen_SetBlendAlpha(0x10, 0);
            } else {
                d              = self->c9ec;
                ((u8 *) state) = gState;
                state->money += d;
                wallet = (Money *) &state->money;
                if (state->money > 999999) {
                    wallet->money = 999999;
                } else if (state->money < 0) {
                    wallet->money = 0;
                }
                if (d > 0) {
                    wallet->flag = 1;
                    wallet->earned += d;
                    if (wallet->earned > 999999 || wallet->earned < 0) {
                        wallet->earned = 999999;
                    }
                } else {
                    wallet->spent -= d;
                    if (wallet->spent > 999999 || wallet->spent < 0) {
                        wallet->spent = 999999;
                    }
                }
                menu = gGame->scene;
                if (menu != 0) {
                    menuId = menu->mode;
                } else {
                    menuId = 0x32;
                }
                if (menuId == 2) {
                    player = gWorld->obj;
                    if (player != 0) {
                        CControllerManager_SendMessage(player + 0x128, 2, 0, 2);
                    }
                    Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
                } else {
                    Game_OpenMenu(gGame, 5, 1, 0, 0, 0);
                }
            }
        }
    }
    if (self->ca00 != 0) {
        return;
    }
    stylus = gStylus;
    if ((((u32) (stylus->flags << 27)) >> 31) == 0) {
        return;
    }
    touchPos.x = stylus->p.x;
    touchPos.y = stylus->p.y;
    if (Stylus_FindRect(stylus, touchPos, data_ov000_0214e9bc, 3, &hitButton) == 0) {
        return;
    }
    CAlienAutopsy_SetButtonState(self, self->c9f7 + 5, 0);
    self->c9f7 = hitButton;
    CAlienAutopsy_SetButtonState(self, self->c9f7 + 5, 1);
    Sound_Play(0x161);
    if (self->c9f4 <= 2) {
        self->c9f4 = self->c9f7;
        self->c9f5 = 0;
    }
}
