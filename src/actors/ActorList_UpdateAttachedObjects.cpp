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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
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
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Rot : Vec3 {
    bool operator!=(const Rot &b) const {
        return !(*this == b);
    }
};

struct Value {
    u8 pad0[4];
    Vec3 pos;
    u8 pad10[3];
    s8 type;
    u8 pad14[0x10];
    Rot rot;
};

struct ValueManager {
    u8 pad0[5];
    u8 count;
};

struct Node3D {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    u8 pad4[0xe - 4];
    u16 fe;
    u8 pad10[0x1c - 0x10];
    Node3D *kids[2];
    ValueManager vm;
    u8 pad2a[0x78 - 0x2a];
    Vec3 pos;
    Rot rot;
    u8 pad90[0xdc - 0x90];
    u8 dirty;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetRot(const Rot &r) {
        if (r != rot) {
            rot   = r;
            dirty = 1;
        }
    }
    const Vec3 &GetPos() const {
        return pos;
    }
    const Rot &GetRot() const {
        return rot;
    }
};

struct ListNodeView {
    Node3D *obj;
    ListNodeView *next;
};

struct Scene {
    u8 pad[4];
    s32 mode;
};

struct Game {
    u8 pad[0xda8];
    Scene *scene;
};

extern "C" {
extern s32 gScreen;
extern Game *gGame;
ListNodeView *CListManager_GetHead(void *);
Value *CObjBgCollision_FindShape(ValueManager *, s32, s32);
Value *CObjBgCollision_GetShape(ValueManager *, s32);
}

static inline s32 GetMode(void) {
    Game *g = gGame;
    return g->scene ? g->scene->mode : 0x32;
}

/* Places the two objects held by each actor (+0x1C) on its attach points, shapes of kind 2 with ids 0 and 1. */
extern "C" void ActorList_UpdateAttachedObjects(void *actorList) {
    Node3D *actor;
    ListNodeView *node;
    s32 i;
    if (gScreen != 0) {
        return;
    }
    if (GetMode() != 2) {
        return;
    }
    /* actor also holds the list head: its second use is a split lifetime, colored after the loop constants */
    actor = (Node3D *) CListManager_GetHead(actorList);
    for (node = (ListNodeView *) actor; node != 0; node = node->next) {
        actor = node->obj;
        if (actor->fe > 1 && actor->kids != 0) {
            for (i = 0; i < 2; i++) {
                if (actor->kids[i] != 0) {
                    actor->v5();
                    Value *attachShape = CObjBgCollision_FindShape(&actor->vm, 2, i);
                    if (attachShape == 0 && actor->vm.count != 0) {
                        attachShape = CObjBgCollision_GetShape(&actor->vm, 0);
                    }
                    if (attachShape != 0) {
                        actor->kids[i]->SetPos(attachShape->pos);
                        if (attachShape->type == 4) {
                            actor->kids[i]->SetRot(attachShape->rot);
                        }
                    } else {
                        actor->kids[i]->SetPos(actor->GetPos());
                        actor->kids[i]->SetRot(actor->GetRot());
                    }
                }
            }
        }
    }
}
