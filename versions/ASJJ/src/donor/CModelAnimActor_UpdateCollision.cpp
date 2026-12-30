/* compiler: 1.2/sp2p3  */
#include "classes.h"
/* CModelAnimActor_UpdateCollision from sims-2-the/src/auto/CModelAnimActor_UpdateCollision.cpp (same code in another game of
 * this workspace), reused by tools/donor_match.py */
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2(s32 *);
};
extern "C" {
extern u8 gFxZero;
extern void CollisionAnim_ApplyFrame(u8 *a, u8 *b, s32 *c, s32 d);
extern void *CObjBgCollision_GetMainShape(u8 *p);

/* Applies the current animation frame (+0x1B8) to the collision shapes, then repositions them with the actor's
 * matrix. */
void CModelAnimActor_UpdateCollision(u8 *self) {
    s32 loc[11];
    u32 val;
    s32 frame;
    s32 frameCount;
    u8 *animObject;
    void *mainShape;
    s32 *o;
    s32 *f;

    if (((CModelAnimActor *) self)->hasCollisionAnim != 0) {
        animObject = ((CModelAnimActor *) self)->mainAnimObj;
        if (animObject != 0) {
            val = *(u32 *) animObject;
        } else {
            val = *(u32 *) &gFxZero;
        }
        frame      = (s32) val >> 12;
        frameCount = ((CModelAnimActor *) self)->collisionFrameCount;
        if (frame >= frameCount) {
            frame = frameCount - 1;
        }
        CollisionAnim_ApplyFrame(self + 0x68, self, (s32 *) &((CModelAnimActor *) self)->pos.x, frame);
    }
    if (((CModelAnimActor *) self)->unk_28 == 0) {
        return;
    }
    mainShape = CObjBgCollision_GetMainShape(self + 0x24);
    ((VA *) mainShape)->f2(&loc[4]);
    o      = (s32 *) mainShape;
    f      = (s32 *) &((CModelAnimActor *) self)->pos.x;
    loc[1] = ((CModelAnimActor *) self)->pos.x;
    o[1]   = loc[1];
    loc[2] = f[1];
    o[2]   = loc[2];
    loc[3] = f[2];
    o[3]   = loc[3];
    loc[0] = loc[7];
    o[2]   = o[2] + loc[7];
}
}
