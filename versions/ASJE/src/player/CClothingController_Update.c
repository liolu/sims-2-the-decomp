/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern s32 gWorld;
void CAnimationControllerParams_Ctor(void *p);
void CMessageControllerParams_Ctor(void *p);
s32 World_FindActor(s32 a, s32 b, s32 c);
void *Mem_New(s32 a, s32 b, s32 c);
void *CActorObject_CtorFromId(void *p, s32 v);
void ControllerParams_Dtor(void *p);
void Actor_PushController(void *o, s32 a, void *p, s32 b);
void Actor_PlayAnim(void *o, s32 a, s32 b, s32 c, s32 d);

/* On the first pass, creates the whirlwind effect (object 0x127) on the player and queues animations 0x8E, 0x8F
 * and messages 0x29, 0x28 of the outfit change. */
void CClothingController_Update(CClothingController *self) {
    u8 paramsBuffer[0x74];
    CActorObject *effect;
    CActor *heroBytes;
    s32 moved;
    s32 coord;

    if (self->effectPending == 0) {
        return;
    }
    CAnimationControllerParams_Ctor(paramsBuffer + 0x18);
    CMessageControllerParams_Ctor(paramsBuffer + 0x54);
    heroBytes          = self->actor;
    heroBytes->unk_1F8 = (u16) (heroBytes->unk_1F8 & ~0x40);
    if (World_FindActor(gWorld, 0xb, 0x127) == 0) {
        effect = Mem_New(0x214, 0, 4);
        if (effect != 0) {
            effect = CActorObject_CtorFromId(effect, 0x127);
        }
        {
            s32 *heroPos = (s32 *) &self->actor->pos.x;
            if (heroPos[0] != (*(s32 *) (paramsBuffer + 0) = *(s32 *) ((u8 *) effect + 0x78 + 0)) ||
                heroPos[1] != (*(s32 *) (paramsBuffer + 4) = *(s32 *) ((u8 *) effect + 0x78 + 4)) ||
                heroPos[2] != (*(s32 *) (paramsBuffer + 8) = *(s32 *) ((u8 *) effect + 0x78 + 8))) {
                moved = 1;
            } else {
                moved = 0;
            }
            if (moved != 0) {
                coord                               = heroPos[0];
                *(s32 *) (paramsBuffer + 0xc)       = coord;
                *(s32 *) ((u8 *) effect + 0x78 + 0) = coord;
                coord                               = heroPos[1];
                *(s32 *) (paramsBuffer + 0x10)      = coord;
                *(s32 *) ((u8 *) effect + 0x78 + 4) = coord;
                coord                               = heroPos[2];
                *(s32 *) (paramsBuffer + 0x14)      = coord;
                *(s32 *) ((u8 *) effect + 0x78 + 8) = coord;
                effect->transformDirty              = 1;
            }
        }
        Actor_PlayAnim(effect, 0x8e, 0, 1, 0);
    }
    *(u8 **) (paramsBuffer + 0x64)                                = *(u8 **) (((u8 *) self) + 4);
    ((CMessageControllerParams *) (paramsBuffer + 0x54))->message = 0x28;
    Actor_PushController(self->actor, 0x21, paramsBuffer + 0x54, 0);
    *(u8 **) (paramsBuffer + 0x38)                                 = *(u8 **) (((u8 *) self) + 4);
    ((CAnimationControllerParams *) (paramsBuffer + 0x18))->animId = 0x8f;
    Actor_PushController(self->actor, 3, paramsBuffer + 0x18, 0);
    *(u8 **) (paramsBuffer + 0x64)                                = *(u8 **) (((u8 *) self) + 4);
    ((CMessageControllerParams *) (paramsBuffer + 0x54))->message = 0x29;
    Actor_PushController(self->actor, 0x21, paramsBuffer + 0x54, 0);
    ((CAnimationControllerParams *) (paramsBuffer + 0x18))->animId = 0x8e;
    Actor_PushController(self->actor, 3, paramsBuffer + 0x18, 0);
    self->effectPending = 0;
    ControllerParams_Dtor(paramsBuffer + 0x54);
    ControllerParams_Dtor(paramsBuffer + 0x18);
}
