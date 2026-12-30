/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gState;
extern CPopupManager *gGame;
extern u8 *gStylus;
typedef struct {
    u16 x, y, w, h;
} Rect;
extern Rect data_02127a70[];
extern s32 gCardPages;
extern u8 gLoadSave[];

void Game_OpenMenu(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
void WirelessSession_Close(void);
void MusicSong_Play(s32 a, s32 b);
s32 Card_HasPage(s32 a, s32 b, s32 c, s32 d);
void Music_StopAll(void);
void Game_ShowPopup(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);

typedef struct {
    u32 pad;
    u8 *a;
    u8 *b;
} Tab;

static inline s32 hit(u16 x, u16 y, Rect *r) {
    u16 rh = r->h;
    u16 rw = r->w;
    u16 ry = r->y;
    u16 rx = r->x;
    if (x >= rx && x < rx + rw && y >= ry && y < ry + rh) {
        return 1;
    }
    return 0;
}

static inline void tabOff(Tab *t) {
    if (t->b != 0 && t->a != 0) {
        *(u32 *) (t->b + 4) &= ~1;
        *(u32 *) (t->a + 4) |= 1;
    }
}

static inline void tabOn(Tab *t) {
    if (t->b != 0 && t->a != 0) {
        *(u32 *) (t->a + 4) &= ~1;
        *(u32 *) (t->b + 4) |= 1;
    }
}

static inline void selTab(u8 *o, s32 n) {
    if (*(s32 *) (o + 0xc0) >= 0) {
        tabOff((Tab *) (o + 0x40) + *(s32 *) (o + 0xc0));
    }
    *(s32 *) (o + 0xc0) = n;
    tabOn((Tab *) (o + 0x40) + *(s32 *) (o + 0xc0));
}

/* Step 7: the player picks one of 3 slots for the received song and can listen to it; the overwrite button saves
 * pages of types 2 and 3. */
void CTradingGame_UpdateSaveSong(CTradingGame *self) {
    s32 command;
    s32 hitSlot;
    s32 i;
    StylusState *stylus;
    u16 x;
    u16 y;
    u8 *callbackObj;

    command = *(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x228);
    if (command == 5) {
        Game_OpenMenu(((u8 *) gGame), 0x18, 0, 0, 0, 0);
        Game_OpenMenu(((u8 *) gGame), 0, 1, 0, 0, 0);
        WirelessSession_Close();
        return;
    }
    if (command == 10) {
        Game_OpenMenu(((u8 *) gGame), 0x2e, 0, 0, 0, 0);
        Game_OpenMenu(((u8 *) gGame), 0x30, 1, 4, *(s32 *) (((u8 *) self) + 0xc0), 0);
        return;
    }
    hitSlot         = -1;
    ((u8 *) stylus) = gStylus;
    if ((((u32) (stylus->touching << 27)) >> 31) == 0) {
        return;
    }
    x = stylus->x;
    y = stylus->y;
    for (i = 0; i < 4; i++) {
        if (hit(x, y, &data_02127a70[i])) {
            hitSlot = (s8) (u8) i;
            break;
        }
    }
    if (hitSlot == 3) {
        selTab(((u8 *) self), hitSlot);
        MusicSong_Play(0, self->tradeData);
        return;
    }
    if (hitSlot != -1 && Card_HasPage(gCardPages, 2, *(s32 *) (gLoadSave + 0xa4), hitSlot) != 0) {
        selTab(((u8 *) self), hitSlot);
        MusicSong_Play(self->chosenSlot, 0);
        return;
    }
    if (hitSlot != -1) {
        Music_StopAll();
        selTab(((u8 *) self), hitSlot);
        return;
    }
    if (self->chosenSlot == -1) {
        return;
    }
    if (hit(x, y, &data_02127a70[4])) {
        tabOn((Tab *) &self->unk_40 + 3);
        if (self->chosenSlot < 3) {
            self->isSong           = 1;
            self->soundPagePending = 1;
            self->cardError        = 0;
            callbackObj            = ((u8 *) self);
            if (callbackObj != 0) {
                callbackObj += 0x24;
            }
            gGame->popupCallback = callbackObj;
            Game_ShowPopup(((u8 *) gGame), 0x97b, 0x97a, 3, 1, 1);
        } else {
            *(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x428) = 5;
        }
    }
}
