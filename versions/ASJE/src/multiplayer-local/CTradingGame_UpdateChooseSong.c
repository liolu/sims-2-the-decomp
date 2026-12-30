/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct Spr {
    s32 unk0;
    s32 flags;
} Spr;

typedef struct Btn {
    s32 unk0;
    Spr *up;
    Spr *down;
} Btn;

typedef struct Obj {
    u8 pad0[0x40];
    Btn btn[4];
    u8 pad70[0x50];
    s32 sel;
} Obj;

extern u8 *gState;
extern u8 *gGame;
extern u8 *gStylus;
typedef struct Rect {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} Rect;

extern Rect data_02127914[];
extern s32 gCardPages;
extern u8 gLoadSave[];

void Game_OpenMenu(u8 *a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 Card_HasPage(s32 a, s32 b, s32 c, s32 d);
void MusicSong_Play(s32 a, s32 b);
void Sound_Play(s32 a);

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

static inline void press(Btn *b) {
    if (b->down != 0 && b->up != 0) {
        b->up->flags &= ~1;
        b->down->flags |= 1;
    }
}

static inline void release(Btn *b) {
    if (b->down != 0 && b->up != 0) {
        b->down->flags &= ~1;
        b->up->flags |= 1;
    }
}

/* Step 1: the player picks one of 3 songs and hears it; the send button puts command 10 in the packet and leads to
 * step 4. */
void CTradingGame_UpdateChooseSong(Obj *self) {
    s32 hitSlot;
    u16 x;
    u16 y;
    StylusState *stylus;
    s32 i;

    if (*(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x228) == 10) {
        Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
        Game_OpenMenu(gGame, 0x30, 1, 4, self->sel, 0);
        return;
    }
    hitSlot         = -1;
    ((u8 *) stylus) = gStylus;
    if ((((u32) (stylus->touching << 27)) >> 31) == 0) {
        return;
    }
    x = stylus->x;
    y = stylus->y;
    for (i = 0; i < 3; i++) {
        if (hit(x, y, &data_02127914[i])) {
            hitSlot = (s8) (u8) i;
            break;
        }
    }
    if (hitSlot != -1 && Card_HasPage(gCardPages, 2, *(s32 *) (gLoadSave + 0xa4), hitSlot) != 0) {
        if (self->sel >= 0) {
            release(&self->btn[self->sel]);
        }
        self->sel = hitSlot;
        press(&self->btn[self->sel]);
        MusicSong_Play(self->sel, 0);
        return;
    }
    if (self->sel == -1) {
        return;
    }
    if (hit(x, y, &data_02127914[3])) {
        self->btn[3].down->flags |= 1;
        self->btn[3].up->flags &= ~1;
        Sound_Play(0x159);
        press(&self->btn[3]);
        *(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x428) = 10;
    }
}
