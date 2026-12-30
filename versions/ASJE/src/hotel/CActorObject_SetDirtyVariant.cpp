/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
};

struct Obj {
    u8 pad0[0xa];
    u16 page;
    u8 padc[0x130 - 0xc];
    V *p130;
};

struct Ent {
    u8 v;
    u8 pad[3];
};

struct Grp {
    Ent e[21];
    s32 count;
};

struct Mgr {
    Grp grp[8];
    u8 pad2c0[0x20];
    s32 cur;
    Obj *list[1];
    s32 Find(Obj *o) {
        s32 i;
        for (i = 0; i < grp[cur].count; i++) {
            if (list[i] == o) {
                return i;
            }
        }
        return -1;
    }
};

struct Game {
    u8 pad[0x41f8];
    Mgr mgr;
};

extern "C" {
extern Game *gState;
void CActorObject_InitBehaviour(Obj *, s32);

/* Replaces the object with its dirty or clean version: cleanId is the clean id, makeDirty is 1 for dirty; also
 * updates the room table (State+0x41F8). */
void CActorObject_SetDirtyVariant(Obj *object, u16 cleanId, s32 makeDirty) {
    s32 i;
    Mgr *rooms;
    if (makeDirty == 1) {
        if (((object->page - cleanId) & 1) == 0) {
            if (object->p130 != 0) {
                object->p130->f1();
            }
            object->p130 = 0;
            object->page++;
            CActorObject_InitBehaviour(object, 0);
        }
    } else {
        if (((object->page - cleanId) & 1) != 0) {
            if (object->p130 != 0) {
                object->p130->f1();
            }
            object->p130 = 0;
            object->page--;
            CActorObject_InitBehaviour(object, 0);
        }
    }
    if (gState->mgr.cur == -1) {
        return;
    }
    rooms = &gState->mgr;
    for (i = 0; i < rooms->grp[rooms->cur].count; i++) {
        if (rooms->list[i] == object) {
            goto found;
        }
    }
    i = -1;
found:
    if (i != -1) {
        rooms->grp[rooms->cur].e[i].v = object->page;
    }
}
}
