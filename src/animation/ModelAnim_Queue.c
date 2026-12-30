/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func020b91f4Flags {
    u16 unk_0 : 2;
    u16 unk_2 : 1;
    u16 unk_3 : 13;
} Func020b91f4Flags;

typedef struct Func020b91f4Obj {
    u8 unk_00[0xAC];
    Func020b91f4Flags unk_AC;
    u8 unk_AE[6];
    u16 unk_B4[5]; /* ring buffer: unk_BE = first, unk_BF = count */
    u8 unk_BE;
    u8 unk_BF;
} Func020b91f4Obj;

void ModelAnim_Play(Func020b91f4Obj *, u16, s32, s32, s32);

/* Adds animation animId to the circular queue (5 slots at +0xB4); starts it right away if nothing is playing. */
void ModelAnim_Queue(Func020b91f4Obj *anim, u16 animId) {
    anim->unk_B4[(anim->unk_BE + anim->unk_BF) % 5] = animId;
    anim->unk_BF++;
    if (anim->unk_AC.unk_2) {
        return;
    }
    ModelAnim_Play(anim, animId, 0, 1, 0);
}
