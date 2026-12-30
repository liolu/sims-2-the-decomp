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
    Fx32 operator-() const {
        return Fx32(-v);
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 &operator+=(const Vec3 &b) {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
    Vec3 &operator-=(const Vec3 &b) {
        x -= b.x;
        y -= b.y;
        z -= b.z;
        return *this;
    }
};

struct Shape {
    void *vt;
    Vec3 pos;
    s16 id;
    u8 f12;
    s8 kind;
    u8 f14;
    u8 f15;
    u8 f16;
};

struct Sphere : Shape {
    Fx32 radius;
};

struct Box : Shape {
    Vec3 half;
};

struct RotBox : Box {
    s32 f24;
    Fx32 angle;
};

struct ShapeV {
    virtual s32 Hit(void *);
};

struct ShapeList {
    u8 pad[5];
    u8 count;
};

struct Thing {
    u8 pad0[0x24];
    ShapeList shapes;
};

struct Part {
    u8 alpha;
    u8 f1;
    u8 state;
    u8 pad3[0x11];
};

struct Anim {
    void *f0;
    Part *parts;
    u8 f8;
    u8 count;
    Part *Get(s32 i) {
        return &parts[i];
    }
};

struct Obj {
    void *vt;
    s32 id;
    Thing *things[6];
    Anim *anims[6];
};

struct Ent {
    u8 pad0[0x78];
    Vec3 pos;
};

struct World {
    u8 pad[0xf8];
    Ent *player;
};

struct Cam {
    Vec3 pos;
};

extern "C" {
extern Cam gCamera;
extern World *gWorld;
void CShapeSphere_CtorAt(Sphere *, const Vec3 &, const Fx32 &);
void CShapeCube_Ctor(Box *);
RotBox *CObjBgCollision_GetShape(void *, s32);
void Vec3_RotateY(Vec3 *v, const Fx32 &a);
s32 CShapeCube_IntersectsSegment(const Vec3 &a, const Vec3 &b, const RotBox &box);
}

static inline Vec3 Id(const Vec3 &v) {
    return v;
}

/* Marks the parts whose box is crossed by the camera-player segment (state 2, alpha goes down) and the rest (state 1,
   alpha goes up), then steps the alpha of every part. */

/* Gradually hides (alpha -3 or +3 per frame, max 31) the walls of model modelIndex that lie between the camera and
 * the player. */
extern "C" void CScene_UpdateWallFade(Obj *self, u16 modelIndex) {
    Sphere camSphere;
    CShapeSphere_CtorAt(&camSphere, gCamera.pos, Fx32(0x5000));
    Sphere playerSphere;
    CShapeSphere_CtorAt(&playerSphere, gWorld->player->pos, Fx32(0x2000));
    Thing *wallModel = self->things[modelIndex];
    Vec3 a           = Id(gCamera.pos);
    Vec3 b           = Id(gWorld->player->pos);
    Box box;
    CShapeCube_Ctor(&box);
    Anim *wallParts = self->anims[modelIndex];
    for (s32 i = 0; i < wallParts->count; i++) {
        wallParts->parts[i].state = 1;
    }
    for (s32 i = 0; i < wallModel->shapes.count; i++) {
        RotBox *wallShape = CObjBgCollision_GetShape(&wallModel->shapes, i);
        s32 id            = wallShape->id;
        a                 = gCamera.pos;
        b                 = gWorld->player->pos;
        b.y += Fx32(0x8000);
        if (wallShape->kind == 4) {
            a -= wallShape->pos;
            b -= wallShape->pos;
            Vec3_RotateY(&a, -wallShape->angle);
            Vec3_RotateY(&b, -wallShape->angle);
            a += wallShape->pos;
            b += wallShape->pos;
        }
        box.pos          = wallShape->pos;
        box.half         = wallShape->half;
        camSphere.pos    = a;
        playerSphere.pos = b;
        if (CShapeCube_IntersectsSegment(a, b, *wallShape)) {
            if (self->id == 5 || self->id == 2 || ((ShapeV *) &box)->Hit(&playerSphere) == 0) {
                self->anims[modelIndex]->Get(id - 1)->state = 2;
            } else {
                if (self->anims[modelIndex]->Get(id - 1)->state != 2) {
                    self->anims[modelIndex]->Get(id - 1)->state = 1;
                }
            }
        } else {
            if (self->anims[modelIndex]->Get(id - 1)->state != 2) {
                self->anims[modelIndex]->Get(id - 1)->state = 1;
            }
        }
    }
    Anim *an2 = self->anims[modelIndex];
    for (s32 i = 0; i < an2->count; i++) {
        Part *p = &an2->parts[i];
        switch (p->state) {
            case 0:
                break;
            case 1:
                if (p->alpha < 0x1f) {
                    p->alpha += 3;
                    if (p->alpha > 0x1f) {
                        p->alpha = 0x1f;
                        p->state = 0;
                    }
                } else {
                    p->state = 0;
                }
                break;
            case 2:
                if (p->alpha != 0) {
                    p->alpha -= 3;
                    if ((s8) p->alpha < 0) {
                        p->alpha = 0;
                        p->state = 0;
                    }
                } else {
                    p->state = 0;
                }
                break;
        }
    }
}
