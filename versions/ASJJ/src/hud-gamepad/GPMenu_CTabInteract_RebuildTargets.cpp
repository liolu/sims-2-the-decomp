/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(const Fx32 &b) const {
        return v < b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
};

struct VObj {
    virtual void f0();
    virtual void f1();
};

struct Item {
    void *ent;
    s32 state;
    s32 nextState;
    Fx32 pos;
    VObj *obj;
};

struct Node {
    Item *data;
    Node *next;
    Node *prev;
};

struct List {
    virtual void f0();
    virtual void f1();
    virtual void Add(Item *);
    virtual void f3();
    virtual void f4();
    virtual void AddFront(Item *);
    virtual void f6();
    virtual void Clear();
    u8 pad[0x30];
};

struct Slot {
    void *ent;
    s32 x4;
    Fx32 pos;
    u8 next;
};

struct Obj {
    u8 pad[0x94];
    Slot slots[32];
    u8 count;
    u8 head;
    u8 cur;
    List list;
    List list2;
    Item *x300;
    Item *x304;
    u8 pad2[8];
    u8 x310;
};

extern "C" {
extern Fx32 gAngle180Deg;
Node *CListManager_GetHead(List *);
Node *CListManager_GetTail(List *);
s32 CListManager_GetCount(List *);
void Mem_Delete(void *);
void Sound_Play(s32);
void *Mem_New(u32, s32, s32);

/* Rebuilds the target list (max 9) in the order of their angles around the player; the one closest to the facing
 * direction becomes the current target. */
void GPMenu_CTabInteract_RebuildTargets(Obj *self) {
    Node *n;
    Item *newItem;
    void *nearestEnt;
    s32 i;

    if (self->count == 0) {
        return;
    }
    nearestEnt = self->slots[self->cur].ent;
    for (n = CListManager_GetHead(&self->list); n != 0; n = n->next) {
        if (n->data->ent == nearestEnt) {
            break;
        }
    }
    if (n == 0) {
        Node *oldNode;
        for (oldNode = CListManager_GetHead(&self->list); oldNode != 0; oldNode = oldNode->next) {
            Item *angleDiff = oldNode->data;
            if (angleDiff != 0) {
                VObj *icon = angleDiff->obj;
                if (icon != 0) {
                    if (icon != 0) {
                        icon->f1();
                    }
                }
                Mem_Delete(angleDiff);
            }
        }
        self->list.Clear();
        self->x310 = 1;
        Sound_Play(0x169);
        newItem = (Item *) Mem_New(0x14, 0, 4);
        if (newItem != 0) {
            newItem->ent       = nearestEnt;
            newItem->state     = 0;
            newItem->nextState = 6;
            newItem->pos.v     = 0;
            newItem->obj       = 0;
        }
        self->list.Add(newItem);
        n          = CListManager_GetHead(&self->list);
        self->x304 = 0;
    }
    if (n->data->state != 2) {
        self->x300 = n->data;
    } else {
        self->x300 = 0;
    }
    if (self->x300 != 0 && self->x300 != self->x304 && self->x310 == 0) {
        Sound_Play(0x16a);
    }
    i              = self->cur;
    Fx32 baseAngle = self->slots[i].pos;
    self->list2.Clear();
    while (1) {
        i = self->slots[i].next;
        if (i == 0xff) {
            i = self->head;
        }
        if (i == self->cur) {
            break;
        }
        if (CListManager_GetCount(&self->list) + CListManager_GetCount(&self->list2) >= 9) {
            break;
        }
        Slot *s      = &self->slots[i];
        s32 isListed = 0;
        Node *listNode;
        for (listNode = CListManager_GetHead(&self->list); listNode != 0; listNode = listNode->next) {
            if (listNode->data->ent == s->ent) {
                isListed = 1;
                break;
            }
        }
        if (isListed == 0) {
            Fx32 angleDiff = s->pos - baseAngle;
            Item *item     = (Item *) Mem_New(0x14, 0, 4);
            if (item != 0) {
                item->ent       = s->ent;
                item->state     = 0;
                item->nextState = 6;
                item->pos.v     = 0;
                item->obj       = 0;
            }
            if (angleDiff >= Fx32(0) && angleDiff < gAngle180Deg) {
                self->list.Add(item);
            } else {
                self->list2.Add(item);
            }
        }
    }
    for (n = CListManager_GetTail(&self->list2); n != 0; n = n->prev) {
        self->list.AddFront(n->data);
    }
}
}
