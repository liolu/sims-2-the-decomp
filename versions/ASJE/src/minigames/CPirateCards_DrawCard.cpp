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

struct Obj {
    u8 pad[0x50];
    Vec2 pos;
};

struct Item {
    u16 *type;
    Obj *obj;
    Vec2 pos;
    u8 sel;
    u8 pad11[3];
};

struct Src {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(u16 *t);
};

struct O {
    u8 pad[0x2f2];
    u8 f2f2;
    u8 pad2f3;
    u8 f2f4;
};

extern "C" {
u16 **CListManager_GetHead(Src *);
u16 **CListManager_GetTail(Src *);
void *Mem_New(s32, s32, s32);
Obj *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Obj *, s32);
void CActorSprite_SetResource(Obj *, void *);
void CActorSprite_SetPriority(void *, s32);
extern u8 data_02117688[];
extern u8 data_0212f820[];

/* Takes a card from list pile (fromHead = 1 head, 0 tail) into the first free slot of hand; faceUp = 1 shows it
 * face up; returns 0 if impossible. */
u8 CPirateCards_DrawCard(O *self, Src *pile, Item *hand, s32 faceUp, u8 fromHead) {
    u8 found = 0;
    u8 i;
    u16 *t;
    void *p;

    for (i = 0; i < 10; i++) {
        if (hand[i].type == NULL) {
            if (CListManager_GetHead(pile) == NULL) {
                break;
            }
            if (fromHead) {
                t = *CListManager_GetHead(pile);
            } else {
                t = *CListManager_GetTail(pile);
            }
            if (t == NULL) {
                break;
            }
            hand[i].type = t;
            pile->f3(t);
            if (faceUp) {
                p = Mem_New(0x74, 0, 4);
                if (p != NULL) {
                    p = CActorSprite_CtorAlloc(p, 0);
                }
                hand[i].obj = (Obj *) p;
                if (*hand[i].type >= 9 && *hand[i].type <= 0x10) {
                    CActorSprite_SetPaletteSlot(hand[i].obj, 2);
                } else {
                    CActorSprite_SetPaletteSlot(hand[i].obj, 1);
                }
                CActorSprite_SetResource(hand[i].obj, data_02117688 + *hand[i].type * 8);
                CActorSprite_SetPriority(hand[i].obj, 1);
                hand[i].obj->pos.x = hand[i].pos.x;
                hand[i].obj->pos.y = hand[i].pos.y;
            } else if (self->f2f4 == 0 && self->f2f2 != 1) {
                p = Mem_New(0x74, 0, 4);
                if (p != NULL) {
                    p = CActorSprite_CtorAlloc(p, 0);
                }
                hand[i].obj = (Obj *) p;
                CActorSprite_SetPaletteSlot(hand[i].obj, 1);
                CActorSprite_SetResource(hand[i].obj, data_0212f820);
                CActorSprite_SetPriority(hand[i].obj, 1);
                hand[i].obj->pos.x = hand[i].pos.x;
                hand[i].obj->pos.y = hand[i].pos.y;
            }
            found = 1;
            break;
        }
    }
    return found;
}
}
