/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gState;
extern u8 *gGame;
extern u8 *gStylus;
typedef struct {
    u16 x, y, w, h;
} Rect;
extern Rect data_02127624[];
extern s32 gCardPages;
extern u8 gLoadSave[];

void Game_OpenMenu(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 Card_HasPage(s32 a, s32 b, s32 c, s32 d);
void Mem_Set(s32 a, s32 b, s32 c);
void Card_ReadPage(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void Sound_Play(s32 a);

typedef struct {
    u32 unk_00;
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

/* Step 2: the player picks one of 6 paintings, with a preview; the send button puts command 9 in the packet and
 * leads to step 3. */
void CTradingGame_UpdateChoosePainting(CTradingGame *self) {
    s32 hitSlot;
    s32 i;
    s32 loaded;
    s32 chosenSlot;
    StylusState *stylus;
    u16 x;
    u16 y;

    if (*(s32 *) (*(u8 **) (gState + 0x4000 + 0x7a4) + 0x228) == 9) {
        Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
        Game_OpenMenu(gGame, 0x30, 1, 3, self->chosenSlot, 0);
        return;
    }
    hitSlot         = -1;
    ((u8 *) stylus) = gStylus;
    if ((((u32) (stylus->touching << 27)) >> 31) == 0) {
        return;
    }
    x = stylus->x;
    y = stylus->y;
    for (i = 0; i < 6; i++) {
        if (hit(x, y, &data_02127624[i])) {
            hitSlot = (s8) (u8) i;
            break;
        }
    }
    if (hitSlot != -1 && Card_HasPage(gCardPages, 1, *(s32 *) (gLoadSave + 0xa4), hitSlot) != 0) {
        selTab(((u8 *) self), hitSlot);
        Mem_Set(self->tradeData, 0, 0x4400);
        chosenSlot = self->chosenSlot;
        loaded     = Card_HasPage(gCardPages, 1, *(s32 *) (gLoadSave + 0xa4), chosenSlot)
                         ? (Card_ReadPage(gCardPages, 1, *(s32 *) (gLoadSave + 0xa4), chosenSlot, self->tradeData, 0), 1)
                         : 0;
        if (loaded != 0) {
            Sound_Play(0x159);
            Game_OpenMenu(gGame, 0x2b, 0, 5, self->tradeData, self->chosenSlot);
            return;
        }
        Game_OpenMenu(gGame, 0x2b, 0, 6, 0, 0);
        return;
    }
    if (self->chosenSlot == -1) {
        return;
    }
    if (hit(x, y, &data_02127624[6])) {
        Sound_Play(0x159);
        tabOn((Tab *) &self->unk_40 + 6);
        *(s32 *) (*(u8 **) (gState + 0x4000 + 0x7a4) + 0x428) = 9;
    }
}
