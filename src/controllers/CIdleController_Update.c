/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 raw[0x30];
    s16 v;
    s16 pad;
    s32 pad2;
} Blk;

extern s32 CActor_GetBasicAnim(void *, s32);
extern s32 Random_GetRange(s32, s32);
extern s32 Random_GetUpTo(s32);
extern s32 CControllerManager_HasController(void *, s32, s32);
extern void CControllerManager_KillByType(void *, s32, s32);
extern void Actor_PlayAnim(void *, s32, s32, s32, s32);
extern void CAnimationControllerParams_Ctor(void *);
extern void Actor_PushController(void *, s32, void *, void *);
extern void ControllerParams_Dtor(void *);

/* Repeats the idle animation. When counter +0x2C reaches 0, plays a random gesture and reloads the counter from
 * +0x30. */
void CIdleController_Update(CIdleController *self) {
    CActor *npc;
    u16 currentAnim;
    Blk animParams;
    s32 animSlot;

    npc = self->actor;
    if (self->enabled == 0) {
        return;
    }
    if (((u32) (npc->unk_1F8 << 31)) >> 31 == 1) {
        if (self->useCharacterAnims == 0) {
            goto l264;
        }
        currentAnim = npc->anim;
        if (currentAnim == CActor_GetBasicAnim(npc, 1)) {
            goto l280;
        }
    l264:
        if (self->useCharacterAnims != 0) {
            goto l28c;
        }
        if (npc->anim != 0) {
            goto l28c;
        }
    l280:
        self->loopsLeft = self->loopsLeft - 1;
    l28c:
        if (self->useCharacterAnims != 0) {
            Actor_PlayAnim(npc, CActor_GetBasicAnim(npc, 1), 0, 1, 0);
        } else {
            Actor_PlayAnim(npc, 0, 0, 1, 0);
        }
    }
    if (self->loopsLeft > 0) {
        return;
    }
    if (CControllerManager_HasController((u8 *) npc + 0xE0, 3, 0) != 0) {
        CControllerManager_KillByType((u8 *) npc + 0xE0, 3, 1);
    }
    CAnimationControllerParams_Ctor(&animParams);
    if (self->useCharacterAnims != 0) {
        if (self->actor->type == 2 && self->actor->id == 0x2D) {
            animParams.v = (s16) CActor_GetBasicAnim(npc, Random_GetRange(0, 2) + 1);
        } else {
            if (Random_GetUpTo(1) != 0) {
                animSlot = 2;
            } else {
                animSlot = 3;
            }
            animParams.v = (s16) CActor_GetBasicAnim(npc, animSlot);
        }
    } else {
        animParams.v = 1;
    }
    Actor_PushController(npc, 3, &animParams, self);
    self->loopsLeft = self->gestureInterval;
    ControllerParams_Dtor(&animParams);
}
