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

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
};

struct Info {
    u8 pad[0xa];
    u16 a;
    u16 b;
};

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual s32 f4(s32 i);
    virtual void f5();
    virtual void f6();
    virtual Info *f7();
    u8 pad4[0x18];
    u8 ready;
};

struct Holder {
    u8 pad[0x130];
    VA *p;
};

struct Entry {
    Holder *h;
    s32 type;
};

struct Spr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Show();
    virtual void Act();
    u32 flags;
    u8 pad8[0xc];
    u32 attr;
    u8 pad18[0x7c];
    u8 f94;
    u8 on;
};

struct Ctx {
    u8 pad[0x6c];
    s32 mode;
};

struct Self {
    u8 pad0[0xc];
    Ctx *ctx;
    u8 pad10[0x5c];
    Spr *b[4];
    s32 n;
    u8 pad80[4];
    u8 f84;
    u8 pad85[0x27b];
    Entry *cur;
    Entry *prev;
    Entry *e308;
    Entry *e30c;
    u8 pad310[4];
    s32 state;
    s32 sel;
    u8 f31c;
    u8 f31d;
};

struct Cam {
    u8 pad[0x10];
    Vec3 v;
};

struct Game {
    u8 pad[0xf8];
    Cam *cam;
};

struct Pad {
    u16 f0;
    u16 trg;
    u16 f4;
    u16 rep;
};

struct Sys {
    u8 pad[8];
    s32 busy;
};

extern "C" {
s32 State_SetInputLock(Cam *, s32, s32);
void Actor_FaceActor(Cam *, Holder *, s32);
void CActorSprite_SetResource(Spr *, void *);
void Sound_Play(s32);
void GPMenu_CCore_SetPortrait(Ctx *, u16, u16);
void GPMenu_CTabInteract_ResetActions(Self *);
void GPMenu_CTabInteract_DrawTargetName(Self *);
extern Game *gWorld;
extern Pad *gPad;
extern Sys *gGame;
extern u8 data_0211f40c[];
extern u8 data_0211f414[];
}

static inline void Deselect(Spr *s) {
    if (s->on != 0) {
        s->on   = 0;
        s->attr = (s->attr & ~0xF000) | 0x1000;
        CActorSprite_SetResource(s, data_0211f40c);
    }
}

static inline void Select(Spr *s) {
    if (s->on == 0) {
        s->on   = 1;
        s->attr = (s->attr & ~0xF000) | 0x2000;
        CActorSprite_SetResource(s, data_0211f414);
        if ((s->flags & 1) == 1) {
            Sound_Play(0x161);
        }
    }
}

/* Handles the keys: A locks the player and opens the actions, up and down choose an action, left and right the
 * target, A runs the action. */
extern "C" void GPMenu_CTabInteract_UpdateKeys(Self *self) {
    s32 choice;
    u16 keys;

    if (self->ctx->mode == 2) {
        return;
    }
    if (self->state == 0) {
        if (self->cur == 0 || self->cur->h == 0 || self->cur->h->p == 0 || self->cur->h->p->ready == 0) {
            self->f31c = 0;
            State_SetInputLock(gWorld->cam, self->f31c, 0);
            self->state = 2;
            if (self->sel < 0) {
                return;
            }
            self->b[self->sel]->Show();
            return;
        }
        choice = self->sel;
        if ((gPad->rep & 0x40) && self->n != 0 && self->f84 != 0) {
            do {
                if (--choice < 0) {
                    choice = self->n - 1;
                }
            } while (self->cur->h->p->f4(choice) == 0);
        }
        if ((gPad->rep & 0x80) && self->n != 0) {
            do {
                if (++choice >= self->n) {
                    choice = 0;
                }
            } while (self->cur->h->p->f4(choice) == 0);
        }
        if (choice != self->sel) {
            Deselect(self->b[self->sel]);
            Select(self->b[choice]);
            self->sel = choice;
        }
        keys = gPad->rep;
        if ((keys & 0x20) && self->e30c != 0) {
            self->cur = self->e30c;
        } else if ((keys & 0x10) && self->e308 != 0) {
            self->cur = self->e308;
        }
        if (self->cur != self->prev) {
            if (self->sel >= 0) {
                Deselect(self->b[self->sel]);
            }
            Sound_Play(0x16a);
            if (gGame->busy == 0) {
                Entry *target = self->cur;
                VA *interactable;
                if (target == 0 || (interactable = target->h->p) == 0 || target->type == 2) {
                    GPMenu_CCore_SetPortrait(self->ctx, 0xFFFF, 0xFFFF);
                } else {
                    Info *portrait = interactable->f7();
                    GPMenu_CCore_SetPortrait(self->ctx, portrait->a, portrait->b);
                }
                GPMenu_CTabInteract_ResetActions(self);
                GPMenu_CTabInteract_DrawTargetName(self);
            } else {
                self->f31d = 1;
            }
            if (self->ctx->mode == 0) {
                Actor_FaceActor(gWorld->cam, self->cur->h, 0);
            }
            if (self->n != 0 && self->f84 != 0) {
                self->sel = 0;
                while (self->cur->h->p->f4(self->sel) == 0) {
                    self->sel++;
                }
                Select(self->b[self->sel]);
            } else {
                self->sel = -1;
            }
            self->prev = self->cur;
        }
        if (gPad->trg & 1) {
            return;
        }
        self->f31c = 0;
        State_SetInputLock(gWorld->cam, self->f31c, 0);
        self->state = 1;
        if (self->sel < 0) {
            return;
        }
        self->b[self->sel]->Show();
        self->b[self->sel]->Act();
    } else if (self->state == 1) {
        if (!(gPad->trg & 1)) {
            return;
        }
        if (self->n == 0) {
            return;
        }
        if (self->f84 == 0) {
            return;
        }
        if (self->cur == 0 || self->cur->h == 0 || self->cur->h->p == 0 || self->cur->h->p->ready == 0) {
            return;
        }
        self->f31c = 1;
        State_SetInputLock(gWorld->cam, self->f31c, 0);
        gWorld->cam->v = Vec3(0, 0, 0);
        if (self->ctx->mode == 0) {
            Actor_FaceActor(gWorld->cam, self->cur->h, 0);
        }
        self->state = 0;
        self->sel   = 0;
        while (self->cur->h->p->f4(self->sel) == 0) {
            self->sel++;
        }
        Select(self->b[self->sel]);
    } else if (self->state == 2) {
        if (!(gPad->trg & 1)) {
            self->state = 1;
        }
    }
}
