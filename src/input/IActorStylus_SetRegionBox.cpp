/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};
struct F {
    s32 v;
    F() {}
};
typedef struct {
    void *vt;
    s32 ref;
    F a, b, c, d;
} Obj;

extern "C" void *Mem_New(s32, s32, s32);
extern "C" u8 IActorStylusRegion_vtable[];
extern "C" u8 CRegionBox_vtable[];

static inline void Init(Obj *o, F a, F b, F c, F d) {
    o->vt  = IActorStylusRegion_vtable;
    o->ref = 1;
    o->vt  = CRegionBox_vtable;
    o->a   = a;
    o->b   = b;
    o->c   = c;
    o->d   = d;
}

/* Gives the element a rectangular touch area: left, top, right and bottom relative to its position. */
extern "C" void IActorStylus_SetRegionBox(IActorStylus *self, F left, F top, F right, F bottom) {
    Obj *oldRegion;
    Obj *newObject;

    oldRegion = (Obj *) self->touchRegion;
    if (oldRegion != NULL) {
        oldRegion->ref = oldRegion->ref - 1;
        if ((oldRegion->ref == 0) && (oldRegion != NULL)) {
            ((VA *) oldRegion)->f1();
        }
    }
    newObject = (Obj *) Mem_New(0x18, 0, 4);
    if (newObject != NULL) {
        Init(newObject, left, top, right, bottom);
    }
    self->touchRegion = newObject;
}
