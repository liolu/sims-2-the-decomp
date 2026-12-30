/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct F {
    u16 a : 2;
    u16 b : 1;
    u16 rest : 13;
} F;
typedef struct O {
    u8 pad[0xac];
    F f;
    u8 padae[0xb4 - 0xae];
    u16 q[5];
    u8 be;
    u8 bf;
} O;
void ModelAnim_Play(O *, u16, s32, s32, s32);

/* Adds animation animId to the circular queue (5 slots at +0xB4); starts it right away if nothing is playing. */
void ModelAnim_Queue(O *anim, u16 animId) {
    anim->q[(anim->be + anim->bf) % 5] = animId;
    anim->bf++;
    if (anim->f.b) {
        return;
    }
    ModelAnim_Play(anim, animId, 0, 1, 0);
}
