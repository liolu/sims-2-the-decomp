/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 gFailureAnims;
extern u8 gFailureVoices;
extern GameWorld *gWorld;
extern void CAnimationControllerParams_Ctor(void *p);
extern void Actor_PushController(u8 *o, s32 a, void *p, s32 b);
extern void CModelAnimActor_EnableControllers(u8 *o, s32 a);
extern void CFadeControllerParams_Ctor(void *p);
extern void CWaitForControllerParams_Ctor(void *p);
extern u8 *Mem_New(s32 size, s32 zero, s32 align);
extern u8 *CActorObject_CtorFromId(u8 *o, s32 a);
extern s32 CActorHero_GetVoiceSound(s32 a, s32 b);
extern void Screen_PushCurrent(s32 a);
extern void Screen_PopCurrent(void);
extern void ControllerParams_Dtor(void *p);

/* Plays the animation and voice of cause +0x28 (tables gFailureAnims and gFailureVoices); with animation 0x67,
 * also creates object 0x101 (Ick Pile) fading in. */
void CFailureController_PlayFailureAnim(CFailureController *self) {
    u8 paramsBuffer[0xc4];
    CActorObject *pile;
    CActor *hero;
    u8 *heroPos;
    s32 moved;
    s32 voiceId;
    s32 coord;

    CAnimationControllerParams_Ctor(paramsBuffer + 0x18);
    ((CAnimationControllerParams *) (paramsBuffer + 0x18))->animId = *(u16 *) (&gFailureAnims + (self->cause << 1));
    voiceId                                                        = *(s32 *) (&gFailureVoices + (self->cause << 2));
    if (voiceId != 0) {
        ((CAnimationControllerParams *) (paramsBuffer + 0x18))->soundId =
            CActorHero_GetVoiceSound((s32) gWorld->player, voiceId);
    }
    if (((CAnimationControllerParams *) (paramsBuffer + 0x18))->animId != 0x135) {
        Actor_PushController(*(u8 **) (((u8 *) self) + 0x4), 3, paramsBuffer + 0x18, 0);
    }
    if (((CAnimationControllerParams *) (paramsBuffer + 0x18))->animId == 0x67) {
        Screen_PushCurrent(0);
        CFadeControllerParams_Ctor(paramsBuffer + 0x54);
        CWaitForControllerParams_Ctor(paramsBuffer + 0x78);
        ((u8 *) pile) = Mem_New(0x214, 0, 4);
        if (pile != 0) {
            ((u8 *) pile) = CActorObject_CtorFromId(((u8 *) pile), 0x101);
        }
        ((CFadeControllerParams *) (paramsBuffer + 0x54))->reverse     = 1;
        ((CFadeControllerParams *) (paramsBuffer + 0x54))->duration    = 8;
        ((CWaitForControllerParams *) (paramsBuffer + 0x78))->duration = 0x1e;
        hero                                                           = self->actor;
        heroPos                                                        = (u8 *) &hero->pos.x;
        coord                                                          = pile->pos.x;
        *(s32 *) (paramsBuffer + 0x0)                                  = coord;
        if (hero->pos.x != coord) {
            goto L1;
        }
        coord                         = pile->pos.y;
        *(s32 *) (paramsBuffer + 0x4) = coord;
        if (*(s32 *) (heroPos + 4) != coord) {
            goto L1;
        }
        coord                         = pile->pos.z;
        *(s32 *) (paramsBuffer + 0x8) = coord;
        if (*(s32 *) (heroPos + 8) == coord) {
            goto L3;
        }
    L1:
        moved = 1;
        goto L2;
    L3:
        moved = 0;
    L2:
        if (moved != 0) {
            coord                          = *(s32 *) heroPos;
            *(s32 *) (paramsBuffer + 0xc)  = coord;
            pile->pos.x                    = coord;
            coord                          = *(s32 *) (heroPos + 4);
            *(s32 *) (paramsBuffer + 0x10) = coord;
            pile->pos.y                    = coord;
            coord                          = *(s32 *) (heroPos + 8);
            *(s32 *) (paramsBuffer + 0x14) = coord;
            pile->pos.z                    = coord;
            pile->transformDirty           = 1;
        }
        pile->flags = (u32) pile->flags & ~1;
        CModelAnimActor_EnableControllers(((u8 *) pile), 1);
        Actor_PushController(((u8 *) pile), 0x46, paramsBuffer + 0x54, 0);
        Actor_PushController(((u8 *) pile), 8, paramsBuffer + 0x78, 0);
        Screen_PopCurrent();
        ControllerParams_Dtor(paramsBuffer + 0x78);
        ControllerParams_Dtor(paramsBuffer + 0x54);
    }
    ControllerParams_Dtor(paramsBuffer + 0x18);
}
