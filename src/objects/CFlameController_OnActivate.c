/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0202bb5cObj {
    u8 unk_00[4];
    s32 unk_04;
} Func0202bb5cObj;

M2C_UNK Actor_PlayAnim(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);

/* On activation, starts flame animation 0 and secondary animation 0xC8 in a loop. */
void CFlameController_OnActivate(void *self) {
    Func0202bb5cObj *controller = self;

    Actor_PlayAnim(controller->unk_04, 0, 1, 1, 0);
    Actor_PlayAnim(controller->unk_04, 0xC8, 1, 1, 0);
}
