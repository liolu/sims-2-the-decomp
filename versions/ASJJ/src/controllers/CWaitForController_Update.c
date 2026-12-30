/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameWorld *gWorld;
extern GameState *gState;
extern CPopupManager *gGame;
extern u16 *gPad;

void CLookAtControllerParams_Ctor(void *a);
void Actor_AddController(s32 a, s32 b, void *c, u8 *d);
void ControllerParams_Dtor(void *a);
void Actor_PlayAnim(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 ModelAnim_IsAtEnd(u8 *a);
s32 Random_GetUpTo(s32 a);
void Sound_PlayAt(s32 a, u8 *b);
s32 CControllerManager_HasController(u8 *a, s32 b, u8 *c);
void CControllerManager_KillByType(u8 *a, s32 b, s32 c);
void Sanity_ClearUrge(u8 *a, s32 b);
void GPMenu_CCore_TriggerFirstAction(...);
void CControllerManager_SendMessage(u8 *a, s32 b, void *c, s32 d);

typedef struct {
    u8 b4;
    u8 b5;
    u8 unk_2[2];
    s32 v8;
    s32 vc;
    s32 v10;
    s32 obj[5];
} Fr;

/* Repeats a wait animation and its variants, then ends when the duration (+0x34) runs out or on key +0x44, sending
 * message 5. */
void CWaitForController_Update(u8 *self) {
    Fr locals;
    CWaitForController *ctrl;
    s32 timeLeft;
    s32 k;
    s32 z;
    s32 t;
    s32 q;
    u8 *tmp;

    ((u8 *) ctrl) = self;
    if (ctrl->started == 0) {
        ctrl->started = 1;
        if (ctrl->lookTarget != 0) {
            CLookAtControllerParams_Ctor(locals.obj);
            locals.obj[4] = ctrl->lookTarget;
            Actor_AddController(*(s32 *) (((u8 *) ctrl) + 4), 4, locals.obj, ((u8 *) ctrl));
            ControllerParams_Dtor(locals.obj);
        }
        if (ctrl->waitAnim != 0x135) {
            Actor_PlayAnim((s32) ctrl->actor, ctrl->waitAnim, 0, 1, 0);
        }
    }

    if (ModelAnim_IsAtEnd((u8 *) &ctrl->actor->model) != 0) {
        if (ctrl->waitAnim != ctrl->actor->anim || Random_GetUpTo(0x64) >= ctrl->variantChance ||
            (ctrl->variantAnimA == 0x135 && ctrl->variantAnimB == 0x135)) {
            if (ctrl->waitSound != -1) {
                Sound_PlayAt(ctrl->waitSound, (u8 *) &ctrl->actor->pos.x);
            }
            Actor_PlayAnim((s32) ctrl->actor, ctrl->waitAnim, 0, 1, 0);
        } else if (ctrl->variantAnimB == 0x135 || Random_GetUpTo(1) == 0) {
            if (ctrl->variantSoundA != -1) {
                Sound_PlayAt(ctrl->variantSoundA, (u8 *) &ctrl->actor->pos.x);
            }
            Actor_PlayAnim((s32) ctrl->actor, ctrl->variantAnimA, 0, 1, 0);
        } else {
            if (ctrl->variantSoundB != -1) {
                Sound_PlayAt(ctrl->variantSoundB, (u8 *) &ctrl->actor->pos.x);
            }
            Actor_PlayAnim((s32) ctrl->actor, ctrl->variantAnimB, 0, 1, 0);
        }
    }

    if ((s32) ctrl->actor == (s32) gWorld->player) {
        enum {
            Z = 0
        } zz;
        if ((s8) ctrl->urgeToClear != -1) {
            Sanity_ClearUrge((u8 *) &gState->sanity, (s8) ctrl->urgeToClear);
        }
        zz        = Z;
        z         = zz;
        locals.v8 = z;
        locals.vc = z;
        if (*(volatile s32 *) ((u8 *) &ctrl->unk_38) != z) {
            q                = ctrl->unk_38;
            locals.v10       = q;
            gState->unk_2178 = q;
        }
        k = ctrl->unk_3C;
        if (k != -1) {
            t                     = ctrl->unk_40;
            tmp                   = (u8 *) &gState->sanity;
            *(s32 *) (tmp + 0x6c) = k;
            *(s32 *) (tmp + 0x70) = t;
        }
    }

    timeLeft = ctrl->framesLeft;
    if (timeLeft != 0) {
        ctrl->framesLeft = (u16) (timeLeft - 1);
        if ((u32) timeLeft <= 1) {
            if (ctrl->triggerMenuAction != 0 && (s32) ctrl->actor == (s32) gWorld->player) {
                tmp = (u8 *) gGame->menuBottom;
                if ((tmp != 0 ? *(s32 *) (tmp + 4) : 0x32) == 0xc) {
                    GPMenu_CCore_TriggerFirstAction(tmp);
                }
            } else {
                if (CControllerManager_HasController(*(u8 **) (((u8 *) ctrl) + 4) + 0xe0, 4, ((u8 *) ctrl)) != 0) {
                    CControllerManager_KillByType(((u8 *) ctrl->actor) + 0xe0, 4, 1);
                }
                locals.b4 = 0;
                CControllerManager_SendMessage(((u8 *) ctrl->actor) + 0x128, 5, &locals.b4, 2);
                tmp = *(u8 **) (((u8 *) ctrl) + 0x2c);
                if (tmp != 0) {
                    *(s32 *) (tmp + 4) = *(s32 *) (tmp + 4) | 0x82;
                }
                if (ctrl->newLinkedActor != 0) {
                    tmp = ctrl->actor->unk_1C;
                    if (tmp != 0) {
                        *(s32 *) (tmp + 4) = *(s32 *) (tmp + 4) | 0x82;
                        tmp                = *(u8 **) (ctrl->actor->unk_1C + 0x130);
                        if (tmp != 0) {
                            if (tmp != 0) {
                                ((void (*)(u8 *))(*(u32 **) tmp)[1])(tmp);
                            }
                            *(s32 *) (ctrl->actor->unk_1C + 0x130) = 0;
                        }
                    }
                    *(s32 *) (*(u8 **) (((u8 *) ctrl) + 4) + 0x1c) = *(s32 *) (((u8 *) ctrl) + 0x30);
                }
                ctrl->finished = 1;
            }
        }
    }

    if (ctrl->exitKeys == 0) {
        return;
    }
    if ((ctrl->exitKeys & gPad[1]) == 0) {
        return;
    }
    if (CControllerManager_HasController(*(u8 **) (((u8 *) ctrl) + 4) + 0xe0, 4, ((u8 *) ctrl)) != 0) {
        CControllerManager_KillByType(((u8 *) ctrl->actor) + 0xe0, 4, 1);
    }
    locals.b5 = 0;
    CControllerManager_SendMessage(((u8 *) ctrl->actor) + 0x128, 5, &locals.b5, 2);
    ctrl->finished = 1;
}
