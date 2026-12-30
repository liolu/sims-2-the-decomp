/* compiler: 1.2/sp2p3  */
#include "game.h"
/* func_020877e4 from sims-2-the/src/auto/func_020877e4.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2(void *);
};
extern "C" {
extern s32 GroundMover_IsOnGround(void *);
extern struct VA *CObjBgCollision_GetMainShape(void *);
extern void Box_Translate(void *, void *, void *);
extern void GroundMover_SetBox(void *, void *);
extern void GroundMover_SetBody(void *, void *);
extern void GroundMover_Move(void *, void *, void *, s32);
typedef struct {

    volatile s32 w[17];
    s32 a[6];
    s32 in[3];
    s32 out[3];
} FR;

/* Moves actor actor by its velocity (+0x10) against the scenery, with gravity (-0.1875, or -0.5 in room 0x13)
 * unless flag 0x40000; the ghost (0x37) goes through walls. */
void World_MoveActor(void *world, void *actor) {
    FR f;
    u8 *worldBytes = (u8 *) world;
    u8 *actorBytes = (u8 *) actor;
    u8 *scene;
    struct VA *r6;
    s32 r3;
    s32 r2;
    s32 z;
    s32 z2;
    s32 m;
    enum {
        ZZ = 0
    } zz;
    enum {
        ZY = 0
    } zy;
    s32 t1;
    s32 t2;
    s32 t3;

    scene = (u8 *) ((GameWorld *) worldBytes)->scene;
    if (scene == ((void *) 0)) {
        return;
    }
    if (*(s32 *) (scene + 0x38) == 0) {
        return;
    }
    if (GroundMover_IsOnGround(actorBytes + 0x34) == 0 && ((u32) ((CActor *) actorBytes)->flags & 0x40000) != 0x40000) {
        if (((GameWorld *) worldBytes)->roomId == 0x13) {
            m                                   = -0x800;
            f.w[0]                              = m;
            f.w[2]                              = m;
            ((CActor *) actorBytes)->velocity.y = m;
        } else {
            m                                   = -0x300;
            f.w[1]                              = m;
            f.w[3]                              = m;
            ((CActor *) actorBytes)->velocity.y = m;
        }
    }
    zz     = ZZ;
    z      = zz;
    f.w[4] = z;
    f.w[9] = z;
    r3     = 1;
    r2     = r3;
    if (((CActor *) actorBytes)->velocity.x == z) {
        f.w[5]  = z;
        f.w[10] = z;
        if (((CActor *) actorBytes)->velocity.y == z) {
            r2 = z;
        }
    }
    if (r2 == 0) {
        zy      = ZY;
        z2      = zy;
        f.w[6]  = z2;
        f.w[11] = z2;
        if (((CActor *) actorBytes)->velocity.z == z2) {
            r3 = z2;
        }
    }
    if (r3 == 0) {
        return;
    }
    r6 = CObjBgCollision_GetMainShape(actorBytes + 0x24);
    if (r6 == ((void *) 0)) {
        return;
    }
    r6->f2((void *) &f.a[0]);
    Box_Translate((void *) &f.a[0], (void *) ((u8 *) r6 + 4), (void *) &f.a[0]);
    GroundMover_SetBox(actorBytes + 0x34, (void *) &f.a[0]);
    if (((u32) ((CActor *) actorBytes)->flags & 0x100) != 0x100) {
        GroundMover_SetBody(actorBytes + 0x34, r6);
    }
    t1      = ((CActor *) actorBytes)->velocity.x;
    f.w[14] = t1;
    f.in[0] = t1;
    t2      = ((CActor *) actorBytes)->velocity.y;
    f.w[15] = t2;
    f.in[1] = t2;
    t3      = ((CActor *) actorBytes)->velocity.z;
    f.w[16] = t3;
    f.in[2] = t3;
    GroundMover_Move((void *) &f.out[0], actorBytes + 0x34, (u8 *) &((CActor *) actorBytes)->velocity.x,
                     *(s32 *) ((u8 *) ((GameWorld *) worldBytes)->scene + 0x38));
    ((CActor *) actorBytes)->velocity.x = f.out[0];
    t2                                  = f.out[1];
    f.w[12]                             = t2;
    ((CActor *) actorBytes)->velocity.y = t2;
    t3                                  = f.out[2];
    f.w[13]                             = t3;
    ((CActor *) actorBytes)->velocity.z = t3;
    if (((CActor *) actorBytes)->id != 0x37) {
        return;
    }
    t1                                  = f.in[0];
    f.w[7]                              = t1;
    ((CActor *) actorBytes)->velocity.x = t1;
    t3                                  = f.in[2];
    f.w[8]                              = t3;
    ((CActor *) actorBytes)->velocity.z = t3;
}
}
