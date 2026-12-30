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
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

struct Queue {
    u8 pad0[8];
    s32 count;
    s32 pos;
    u8 items[8];
    u8 pad18[0x14];
    s32 f2c;
    s32 f30;
    u8 &At(u32 i) {
        return items[i];
    }
    void Insert(u8 v) {
        s32 i;
        for (i = count; i > pos; i--) {
            At(i) = At(i - 1);
        }
        items[pos] = v;
        pos++;
        count++;
    }
    void Clear() {
        count = 0;
        pos   = 0;
    }
};

struct Actor {
    void *vt;
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x6c];
    Vec3 pos;
    u8 pad84[0x5c];
    u8 fe0[0x48];
    u8 f128[8];
    Queue *queue;
    Actor *partner;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct Ent {
    u8 pad0[4];
    Vec3 pos;
};

struct Obj {
    void *vt;
    Actor *owner;
    u8 pad8[0x3c];
    Actor *target;
    u8 pad48[4];
    u16 id;
};

struct Info {
    s32 id;
    s32 type;
    s8 kind;
};

struct Slot {
    u8 type, a, b, c;
};

struct Group {
    Slot slots[14];
    s32 counts[7];
    s32 n;
};

extern "C" {
extern u16 data_0211d648[];
void *Mem_New(s32, s32, s32);
Actor *CActorObject_CtorFromId(void *, s32);
u16 RoomGrid_GetFileId(s32);
s32 RomBin_Load(s32);
void RoomGrid_PlaceActor(Actor *, s32, s32, s32, s32);
}

struct Party {
    Group groups[8];
    u8 pad2c0[0x20];
    s32 cur;
    Actor *actors[14];
    Group &Cur() {
        return groups[cur];
    }
    void Find(s32 &i, Actor *a) {
        for (i = 0; i < Cur().n; i++) {
            if (actors[i] == a) {
                return;
            }
        }
        i = -1;
    }
    void Replace(s32 idx, Actor *old, s32 kind) {
        Slot *s  = &groups[*(volatile s32 *) &cur].slots[idx];
        Queue *q = old->queue;
        s->type  = data_0211d648[q->f30 * 3 + kind];
        Cur().counts[q->f2c]--;
        Cur().counts[0]++;
        actors[idx] = 0;
        void *mem   = Mem_New(0x214, 0, 4);
        Actor *n    = (Actor *) mem;
        if (mem) {
            n = CActorObject_CtorFromId(mem, s->type);
        }
        actors[idx] = n;
        actors[idx]->flags &= ~1;
        RoomGrid_PlaceActor(actors[idx], s->a, s->b, s->c, RomBin_Load(RoomGrid_GetFileId(cur)));
    }
};

struct Sim {
    u8 pad0[0x1a];
    u8 state;
    u8 pad1b[0x11];
};

struct Game {
    u8 pad0[0x21dc];
    Sim sims[4];
    u8 pad228c[0x41f8 - 0x228c];
    Party party;
};

struct Mode {
    u8 pad0[4];
    s32 state;
};

struct Sys {
    u8 pad0[0xdac];
    Mode *mode;
};

struct World {
    u8 pad0[0xf4];
    s32 level;
};

struct Msg03 {
    u8 base[0x10];
    u8 pad10[0x20];
    u16 kind;
    u8 pad32[0xa];
};

struct Msg21 {
    u8 base[0x10];
    Actor *who;
    u16 kind;
    u8 pad16[2];
    s32 arg;
};

struct Msg10 {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[0x14];
};

struct Msg1b {
    u8 base[0x10];
    Vec3 pos;
    u8 pad1c[8];
    Fx32 speed;
    u8 pad28[0xc];
};

struct Msg4a {
    u8 base[0x10];
    s32 f10;
    u8 pad14[4];
};

extern "C" {
void CControllerManager_KillChildren(void *, Obj *);
void IInteractable_SaveActions(Queue *);
void GPMenu_CCore_RefreshTarget(Mode *, Actor *);
s32 Random_GetRange(s32, s32);
s32 Hotel_IsPenthouseOccupied(Party *);
void *Mem_New(s32, s32, s32);
Actor *CActorObject_CtorFromId(void *, s32);
u16 RoomGrid_GetFileId(s32);
s32 RomBin_Load(s32);
void RoomGrid_PlaceActor(Actor *, s32, s32, s32, s32);
void CGuisseppiController_StartVandalize(Obj *, Actor *, Actor *, s32);
void CWaypointControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CGradualLookAtControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void CMoneyControllerParams_Ctor(void *);
void Actor_PushController(Actor *, s32, void *, void *);
s32 CActor_GetBasicAnim(Actor *, s32);
void Actor_PlayAnim(Actor *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);
void CInteractableBrochureRack_SetStockTexture(Queue *, s32);
Ent *Actor_FindNearestUsePoint(Actor *, const Vec3 *);
void CGuisseppiController_StartReactToMess(Obj *);
void CGuisseppiController_StartLookAtObject(Obj *);
void CControllerManager_SendMessage(void *, s32, Actor *, s32);
extern Info gGuisseppiObjectActions[];
extern Sys *gGame;
extern Game *gState;
extern World *gWorld;

/* Chooses the action in front of object object from table gGuisseppiObjectActions (id, reaction 0 to 4, column):
 * use, look, criticize, take a brochure or, in mood 1, vandalize. */
s32 CGuisseppiController_OnReachObject(Obj *self, Actor *object) {
    s32 actionIndex;
    u16 i;

    self->target = object;
    if (self->target->partner == 0) {
        self->id              = self->target->id;
        self->target->partner = self->owner;
        self->owner->partner  = self->target;
        CControllerManager_KillChildren(self->owner->fe0, self);
        actionIndex = self->target->id;
        for (i = 0; gGuisseppiObjectActions[i].id != 0x14b; i++) {
            if (actionIndex == gGuisseppiObjectActions[i].id) {
                actionIndex = i;
                break;
            }
        }
        IInteractable_SaveActions(self->owner->queue);
        self->owner->queue->Insert(0x5c);
        Mode *m = gGame->mode;
        if ((m ? m->state : 0x32) == 0xc) {
            GPMenu_CCore_RefreshTarget(m, self->owner);
        }
        if (gState->sims[self->owner->id].state == 1) {
            actionIndex = gGuisseppiObjectActions[actionIndex].kind;
            if (actionIndex != -1 && gState->party.cur != -1 && Random_GetRange(0, 1000) < 0x32 &&
                (gWorld->level != 0x14 || Hotel_IsPenthouseOccupied(&gState->party) == 0)) {
                Slot *s;
                Actor *oldActor;
                s32 slotIndex;
                Party *p;
                Queue *q;
                void *memory;
                Actor *n;
                p = &gState->party;
                p->Find(slotIndex, self->target);
                oldActor = (*(Game *volatile *) &gState)->party.actors[slotIndex];
                s        = &p->groups[*(volatile s32 *) &p->cur].slots[slotIndex];
                q        = oldActor->queue;
                s->type  = data_0211d648[q->f30 * 3 + actionIndex];
                p->Cur().counts[q->f2c]--;
                p->Cur().counts[0]++;
                p->actors[slotIndex] = 0;
                memory               = Mem_New(0x214, 0, 4);
                n                    = (Actor *) memory;
                if (memory) {
                    n = CActorObject_CtorFromId(memory, s->type);
                }
                p->actors[slotIndex] = n;
                p->actors[slotIndex]->flags &= ~1;
                RoomGrid_PlaceActor(p->actors[slotIndex], s->a, s->b, s->c, RomBin_Load(RoomGrid_GetFileId(p->cur)));
                CGuisseppiController_StartVandalize(self, oldActor, p->actors[slotIndex], actionIndex);
            }
        } else {
            s32 n       = actionIndex;
            actionIndex = gGuisseppiObjectActions[n].type;
            if (actionIndex == 3) {
                if (gGuisseppiObjectActions[n].id == 0x2a) {
                    Msg1b walkParams;
                    Msg03 animParams;
                    Msg10 lookParams;
                    CWaypointControllerParams_Ctor(&walkParams);
                    walkParams.pos   = self->target->GetPos();
                    walkParams.speed = Fx32(0xa000);
                    CAnimationControllerParams_Ctor(&animParams);
                    CGradualLookAtControllerParams_Ctor(&lookParams);
                    lookParams.pos  = self->target->GetPos();
                    animParams.kind = 0x54;
                    Actor_PushController(self->owner, 3, &animParams, self);
                    Actor_PushController(self->owner, 0x10, &lookParams, self);
                    Actor_PushController(self->owner, 0x1b, &walkParams, self);
                    Actor_PlayAnim(self->owner, CActor_GetBasicAnim(self->owner, 0), 0, 1, 0);
                    ControllerParams_Dtor(&lookParams);
                    ControllerParams_Dtor(&animParams);
                    ControllerParams_Dtor(&walkParams);
                } else if (gGuisseppiObjectActions[n].id == 0x69) {
                    Msg21 msgParams;
                    Msg1b walkParams;
                    Msg03 animParams;
                    Msg10 lookParams;
                    CMessageControllerParams_Ctor(&msgParams);
                    msgParams.who  = self->owner;
                    msgParams.kind = 0x5e;
                    CWaypointControllerParams_Ctor(&walkParams);
                    walkParams.pos   = self->target->GetPos();
                    walkParams.speed = Fx32(0x8000);
                    CAnimationControllerParams_Ctor(&animParams);
                    CGradualLookAtControllerParams_Ctor(&lookParams);
                    lookParams.pos  = self->target->GetPos();
                    animParams.kind = 0x52;
                    Actor_PushController(self->owner, 0x21, &msgParams, self);
                    Actor_PushController(self->owner, 3, &animParams, self);
                    Actor_PushController(self->owner, 0x10, &lookParams, self);
                    Actor_PushController(self->owner, 0x1b, &walkParams, self);
                    Actor_PlayAnim(self->owner, CActor_GetBasicAnim(self->owner, 0), 0, 1, 0);
                    ControllerParams_Dtor(&lookParams);
                    ControllerParams_Dtor(&animParams);
                    ControllerParams_Dtor(&walkParams);
                    ControllerParams_Dtor(&msgParams);
                } else if (gGuisseppiObjectActions[n].id == 0x37) {
                    if (gState->party.pad2c0[5] != 0) {
                        Queue *q = self->target->queue;
                        gState->party.pad2c0[5]--;
                        CInteractableBrochureRack_SetStockTexture(q, gState->party.pad2c0[5]);
                        q->Clear();
                        q->Insert(0x3d);
                        Msg1b walkParams;
                        Msg03 animParams;
                        Msg10 lookParams;
                        Msg4a moneyParams;
                        CWaypointControllerParams_Ctor(&walkParams);
                        walkParams.pos   = Actor_FindNearestUsePoint(self->target, &self->owner->pos)->pos;
                        walkParams.speed = Fx32(0x2000);
                        CAnimationControllerParams_Ctor(&animParams);
                        CGradualLookAtControllerParams_Ctor(&lookParams);
                        lookParams.pos  = self->target->GetPos();
                        animParams.kind = 0x52;
                        CMoneyControllerParams_Ctor(&moneyParams);
                        moneyParams.f10 = 0xf;
                        Actor_PushController(self->owner, 0x4a, &moneyParams, self);
                        Actor_PushController(self->owner, 3, &animParams, self);
                        Actor_PushController(self->owner, 0x10, &lookParams, self);
                        Actor_PushController(self->owner, 0x1b, &walkParams, self);
                        Actor_PlayAnim(self->owner, CActor_GetBasicAnim(self->owner, 0), 0, 1, 0);
                        ControllerParams_Dtor(&moneyParams);
                        ControllerParams_Dtor(&lookParams);
                        ControllerParams_Dtor(&animParams);
                        ControllerParams_Dtor(&walkParams);
                    } else {
                        CGuisseppiController_StartReactToMess(self);
                    }
                }
            }
            if (actionIndex == 1) {
                CGuisseppiController_StartLookAtObject(self);
            } else if (actionIndex == 2) {
                CGuisseppiController_StartReactToMess(self);
            } else if (actionIndex == 0) {
                CControllerManager_SendMessage(self->target->f128, 0xa, self->owner, 2);
            }
        }
    }
    return 0;
}
}
