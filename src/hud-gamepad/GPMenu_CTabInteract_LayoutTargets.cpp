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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Item {
    s32 a;
    s32 mode;
    s32 n;
    Fx32 xc;
};

struct Node {
    Item *item;
    Node *next;
    Node *prev;
};

struct List {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual Node *f6(Item *it);
};

struct Obj {
    u8 pad[0x298];
    List list;
    u8 pad2[0x300 - 0x29c];
    Item *x300;
    u8 pad3[4];
    Item *x308;
    Item *x30c;
};

extern "C" {
Fx32 GPMenu_CTabInteract_GetTargetSpacing(Obj *self, Item *it);
}

/* Recenters the current target by 3 pixels per frame, computes the positions of the others and keeps the
 * neighbours at +0x308 and +0x30C. */
extern "C" void GPMenu_CTabInteract_LayoutTargets(Obj *self) {
    Node *curNode;
    Node *n;
    if (self->x300 == 0) {
        return;
    }
    curNode = self->list.f6(self->x300);
    if (curNode == 0) {
        self->x300 = 0;
        return;
    }
    Fx32 offset = self->x300->xc;
    if (offset.v != 0) {
        Fx32 direction = offset > Fx32(0) ? Fx32(-0x1000) : Fx32(0x1000);
        self->x300->xc += direction * Fx32(0x3000);
        if (direction * self->x300->xc > Fx32(0)) {
            self->x300->xc = Fx32(0);
        }
    }
    Fx32 pos = self->x300->xc + GPMenu_CTabInteract_GetTargetSpacing(self, self->x300);
    for (n = curNode->next; n != 0; n = n->next) {
        Item *it = n->item;
        it->xc   = pos;
        pos += GPMenu_CTabInteract_GetTargetSpacing(self, it);
    }
    pos = self->x300->xc - GPMenu_CTabInteract_GetTargetSpacing(self, self->x300);
    for (n = curNode->prev; n != 0; n = n->prev) {
        Item *it = n->item;
        it->xc   = pos;
        pos -= GPMenu_CTabInteract_GetTargetSpacing(self, it);
    }
    if (curNode->next != 0) {
        self->x308 = curNode->next->item;
        if (self->x308->mode == 2) {
            self->x308 = 0;
        }
    } else {
        self->x308 = 0;
    }
    if (curNode->prev != 0) {
        self->x30c = curNode->prev->item;
        if (self->x30c->mode == 2) {
            self->x30c = 0;
        }
    } else {
        self->x30c = 0;
    }
}
