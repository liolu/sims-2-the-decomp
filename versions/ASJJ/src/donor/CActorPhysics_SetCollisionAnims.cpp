/* compiler: 1.2/sp2p3  */
#include "classes.h"
/* func_02014e5c from sims-2-the/src/auto/func_02014e5c.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(s32);
};
extern "C" {
extern void CollisionAnim_SetTable(void *, s32, s32);

/* Attaches to the actor the animated collision table of its model, stored in the structure at +0x68. */
void CActorPhysics_SetCollisionAnims(void *self, s32 arg1, s32 tableSize) {
    u8 *actorBytes = (u8 *) self;
    if (arg1 == 0) {
        return;
    }
    if (tableSize == 0) {
        return;
    }
    ((CActorPhysics *) actorBytes)->flags |= 4;
    CollisionAnim_SetTable(actorBytes + 0x68, arg1, tableSize);
    ((VA *) self)->f4(0);
}
}
