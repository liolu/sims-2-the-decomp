/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern s32 gScreen;
extern u8 *gStylus;
extern u16 *gPad;

typedef struct {
    u8 pad0[0x8];
    s32 state;
    s32 result;
    s32 mode;
    u8 pad14[0x1c - 0x14];
    s32 f1c;
    s32 f20;
    u8 pad24[0x544 - 0x24];
    s32 h;
    s32 y;
    u8 pad54c[0x550 - 0x54c];
    s32 w;
    s32 sel;
    u16 tiles[32][32];
    u8 padd58[0xd88 - 0xd58];
    s32 choice;
    u8 active;
    u8 hit;
    u8 pressed;
    u8 started;
    u8 padd90[0xd98 - 0xd90];
    s32 screen;
} O;

void CPopupManager_DrawButtons(O *o, u16 *t, s32 k);
void Sound_Play(s32 se);

static inline s32 ButtonCol(O *o, s32 i) {
    s32 col;
    if (o->mode == 2) {
        if (i == 0) {
            col = (o->w >> 5) - 1;
        } else {
            col = (o->w >> 5) * 3 - 2;
        }
    } else {
        col = (o->w >> 4) - 1;
    }
    return col;
}

static inline s32 ButtonX(O *o, s32 i) {
    return 0x80 - (o->w >> 1) + ButtonCol(o, i) * 8;
}

static inline u16 *Screen(O *o) {
    return (u16 *) (gScreen * 0x200000 + 0x6000000 + o->screen * 0x800);
}

static inline void PlaySe(O *o) {
    if (o->result == 0) {
        Sound_Play(0x160);
    } else if (o->result == 1) {
        Sound_Play(0x159);
    }
}

/* Handles the buttons of an open message with the stylus or A, B and Start; the chosen button goes to +0xC (0 =
 * sound 0x160, 1 = sound 0x159) and starts closing. */
void CPopupManager_UpdateButtons(O *self) {
    u8 *stylus = gStylus;
    if (((u32) (*stylus << 29) >> 31) != 0 && self->pressed == 0) {
        s32 touchX = ((StylusState *) stylus)->x;
        s32 touchY = ((StylusState *) stylus)->y;
        s32 x;
        s32 y;
        if (self->active) {
            if (self->choice >= 0) {
                x = ButtonX(self, self->choice);
                y = self->sel * 8;
                y = self->h + y;
                if (touchX >= x && touchX < x + 24 && touchY >= y && touchY < y + 24) {
                    CPopupManager_DrawButtons(self, Screen(self), self->choice);
                    self->hit = 1;
                } else {
                    CPopupManager_DrawButtons(self, Screen(self), 3);
                    self->hit = 0;
                }
            }
        } else {
            if (self->mode == 2) {
                x = ButtonX(self, 0);
                y = self->sel;
                y = self->h + y * 8;
                if (touchX >= x && touchX < x + 24 && touchY >= y && touchY < y + 24) {
                    self->choice = 0;
                } else {
                    x = ButtonX(self, 1);
                    y = self->sel;
                    y = self->h + y * 8;
                    if (touchX >= x && touchX < x + 24 && touchY >= y && touchY < y + 24) {
                        self->choice = 1;
                    } else {
                        self->choice = -1;
                    }
                }
            } else {
                x = ButtonX(self, self->mode);
                y = self->sel * 8;
                y = self->h + y;
                if (touchX >= x && touchX < x + 24 && touchY >= y && touchY < y + 24) {
                    self->choice = self->mode;
                } else {
                    self->choice = -1;
                }
            }
            CPopupManager_DrawButtons(self, Screen(self), self->choice);
            self->active = 1;
            self->hit    = self->choice >= 0;
        }
    } else if (self->active) {
        if (self->hit) {
            self->state  = 3;
            self->f1c    = 0;
            self->f20    = 8;
            self->result = self->choice;
            PlaySe(self);
        }
        self->active = 0;
        CPopupManager_DrawButtons(self, Screen(self), 3);
    }
    if (self->active) {
        return;
    }
    if (self->state == 3) {
        return;
    }
    if (self->started == 0) {
        if (gPad[1] & 1) {
            return;
        }
        if (gPad[1] & 2) {
            return;
        }
    }
    if (self->started == 0) {
        self->started = 1;
        self->pressed = 0;
    }
    if ((gPad[3] & 8) && self->mode < 2) {
        self->state  = 3;
        self->f1c    = 0;
        self->f20    = 8;
        self->result = self->mode;
        return;
    }
    if ((gPad[1] & 1) || (gPad[1] & 2)) {
        self->pressed = 1;
        if (self->mode == 2) {
            self->result = (gPad[1] & 1) != 0;
        } else {
            self->result = self->mode;
        }
        CPopupManager_DrawButtons(self, Screen(self), self->result);
    }
    if (self->pressed == 0) {
        return;
    }
    if (gPad[1] & 1) {
        return;
    }
    if (gPad[1] & 2) {
        return;
    }
    self->state = 3;
    self->f1c   = 0;
    self->f20   = 8;
    CPopupManager_DrawButtons(self, Screen(self), 3);
    PlaySe(self);
}
