/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

struct Child {
    u8 pad0[4];
    u32 flags;
    u8 pad1[0x130 - 8];
    VA *sub;
    u8 pad2[0x144 - 0x134];
    s32 snd;
};

struct Owner {
    u8 pad0[0x1c];
    Child *child[2];
    u8 pad1[0x78 - 0x24];
    s32 pos[3];
};

struct Obj {
    u8 pad0[0x13];
    u8 done;
    u8 pad1[0x28 - 0x14];
    u16 ids[2];
    Child *ptrs[2];
    u16 anim;
    u8 loop;
    u8 pad2;
    Owner *owner;
};

extern "C" {
void *Mem_New(s32 size, s32 a, s32 b);
Child *CActorObject_CtorFromId(void *p, u16 id);
s32 Sound_PlayAt(s32 a, s32 *pos);
void Actor_PlayAnim(Child *c, s32 anim, s32 loop, s32 a, s32 b);

static inline void SetSnd(Owner *ow, s32 i, s32 k) {
    Child *ch = ow->child[i];
    ch->snd   = Sound_PlayAt(k, ow->pos);
}

/* Removes the held objects (actor +0x1C and +0x20), creates or attaches the new ones, starts their animation and
 * sometimes their sound, then finishes. */
void CAttachObjectController_Update(Obj *self) {
    s32 i;
    for (i = 0; i < 2; i++) {
        Child *held = self->owner->child[i];
        if (held != 0) {
            held->flags |= 0x82;
            if (self->owner->child[i]->sub != 0) {
                VA *s = self->owner->child[i]->sub;
                if (s != 0) {
                    s->f1();
                }
                self->owner->child[i]->sub = 0;
            }
            self->owner->child[i] = 0;
        }
        if (self->ids[i] != 0x14b) {
            void *newObject = Mem_New(0x214, 0, 4);
            if (newObject != 0) {
                newObject = CActorObject_CtorFromId(newObject, self->ids[i]);
            }
            self->owner->child[i] = (Child *) newObject;
            if (self->ids[i] == 0x111) {
                SetSnd(self->owner, i, 0xd4);
            } else if (self->ids[i] == 0x110 || self->ids[i] == 0x10f || self->ids[i] == 0x113) {
                SetSnd(self->owner, i, 0x46);
            } else if (self->ids[i] == 0x114) {
                SetSnd(self->owner, i, 0xc8);
            }
        } else {
            if (self->ptrs[i] != 0) {
                self->owner->child[i] = self->ptrs[i];
            }
        }
        if (self->owner->child[i] != 0 && self->anim != 0x135) {
            Actor_PlayAnim(self->owner->child[i], self->anim, self->loop != 0, 1, 0);
        }
    }
    self->done = 1;
}
}
