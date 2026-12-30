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
static inline u32 ReadU32(u32 **s) {
    u32 *p = *s;
    u32 v  = *p++;
    *s     = p;
    return v;
}

struct Base {
    virtual void Load(u32 **s);
};

struct Elem : Base {
    Fx32 x, y, z;
};

struct E24 : Elem {
    u8 pad[0x24 - 0x10];
};
struct E30 : Elem {
    u8 pad[0x30 - 0x10];
};

struct Owner {
    void *arr;
    u8 count;
    u8 type;
};

extern "C" void *Mem_NewArray(s32 a, s32 b, s32 c);
extern "C" void *__cxa_vec_newinit(void *a, s32 b, s32 c, s32 d, void *e, void *f);
extern "C" void CCollisionTranslateSphere_Ctor(void);
extern "C" void CCollisionTranslateCubeRot_Ctor(void);
extern "C" void CCollisionTranslateCube_Ctor(void);
extern "C" void CCollisionTranslateCylinder_Ctor(void);

static inline Fx32 ReadFx(u32 **s) {
    return Fx32(ReadU32(s));
}

static inline Elem *Get(Owner *o, s32 i) {
    switch (o->type) {
        case 0:
            return &((E24 *) o->arr)[i];
        case 4:
            return &((E30 *) o->arr)[i];
        case 5:
            return &((E24 *) o->arr)[i];
        case 3:
            return &((E24 *) o->arr)[i];
    }
    return 0;
}

/* Creates n shapes of the type given by group o and reads their center, then their dimensions, from stream s. */
extern "C" s32 Collision_ParseTranslateShapes(Owner *o, u32 **s, s32 n) {
    void *shapeArray;
    s32 i;
    switch (o->type) {
        case 0:
            shapeArray =
                __cxa_vec_newinit(Mem_NewArray(n * 0x24, 3, 4), n, 0x24, 0, (void *) CCollisionTranslateSphere_Ctor, 0);
            break;
        case 4:
            shapeArray =
                __cxa_vec_newinit(Mem_NewArray(n * 0x30, 3, 4), n, 0x30, 0, (void *) CCollisionTranslateCubeRot_Ctor, 0);
            break;
        case 5:
            shapeArray = __cxa_vec_newinit(Mem_NewArray(n * 0x24, 3, 4), n, 0x24, 0, (void *) CCollisionTranslateCube_Ctor, 0);
            break;
        case 3:
            shapeArray =
                __cxa_vec_newinit(Mem_NewArray(n * 0x24, 3, 4), n, 0x24, 0, (void *) CCollisionTranslateCylinder_Ctor, 0);
            break;
        default:
            shapeArray = 0;
            break;
    }
    o->arr = shapeArray;
    for (i = 0; i < n; i++) {
        Elem *e = Get(o, i);
        e->x    = ReadFx(s);
        e->y    = ReadFx(s);
        e->z    = ReadFx(s);
        e->Load(s);
        o->count++;
    }
    return 1;
}
