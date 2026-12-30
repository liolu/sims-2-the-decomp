/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VB {
    virtual void f0();
    virtual void f1();
    virtual void f2(s32 *out);
};
extern "C" void CollisionAnim_ApplyFrame(void *, void *, void *, s32);
extern "C" void *CObjBgCollision_GetMainShape(void *);

/* Repositions the actor's main and secondary collision shapes (+0x24) from its current matrix. */
extern "C" void CActorPhysics_UpdateCollision(void *self) {
    u8 *actorBytes = (u8 *) self;
    volatile s32 scratch[10];
    void *mainShape;
    u8 *posPtr;
    s32 a;
    s32 v;
    if (((CActorPhysics *) actorBytes)->unk_72 != 0) {
        CollisionAnim_ApplyFrame(actorBytes + 0x68, self, (u8 *) &((CActorPhysics *) actorBytes)->pos.x, 0);
    }
    if (((CActorPhysics *) actorBytes)->unk_28 == 0) {
        return;
    }
    mainShape = CObjBgCollision_GetMainShape(actorBytes + 0x24);
    ((VB *) mainShape)->f2((s32 *) (void *) &scratch[4]);
    a                                 = ((CActorPhysics *) actorBytes)->pos.x;
    scratch[1]                        = a;
    *(s32 *) ((u8 *) mainShape + 4)   = a;
    posPtr                            = (u8 *) &((CActorPhysics *) actorBytes)->pos.x;
    a                                 = *(s32 *) (posPtr + 4);
    scratch[2]                        = a;
    *(s32 *) ((u8 *) mainShape + 8)   = a;
    a                                 = *(s32 *) (posPtr + 8);
    scratch[3]                        = a;
    *(s32 *) ((u8 *) mainShape + 0xC) = a;
    v                                 = scratch[7];
    scratch[0]                        = v;
    *(s32 *) ((u8 *) mainShape + 8)   = *(s32 *) ((u8 *) mainShape + 8) + v;
}
