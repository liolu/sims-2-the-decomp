/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
struct VC {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4(s32 a);
};
extern "C" void ModelAnim_Play(void *p, s32 a, s32 b, s32 c, u8 d);

/* Plays animation anim on the actor's model (looping = loop, reversed = reversed), then loads its animated
 * collisions. */
extern "C" void Actor_PlayAnim(CActor *actorBytes, s32 anim, s32 looping, s32 arg3, u8 reversed) {
    ModelAnim_Play((u8 *) &actorBytes->model, anim, looping, arg3, reversed);
    ((VC *) ((u8 *) actorBytes))->f4(*(u16 *) (((u8 *) actorBytes) + 0x1FC));
}
