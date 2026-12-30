/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameWorld *gWorld;
void *ScriptGroup_GetActor(void *a, s32 b);
void CAnimationControllerParams_Ctor(void *p);
void CAttachObjectControllerParams_Ctor(void *p);
void CAttachedObjAnimControllerParams_Ctor(void *p);
void CRunScriptControllerParams_Ctor(void *p);
void Actor_PushController(void *o, s32 a, void *p, s32 b);
void ControllerParams_Dtor(void *p);

/* Script command 0x51: chains animations and the attached object 0x11B on an actor, with script p2 at the start;
 * exact role unknown. */
void Script_OpPlayAttachedObjectSequence(u8 *context, u8 *params) {
    u8 frame[0x8c];
    void *actor;
    u8 i = params[0];
    u8 j = params[1];

    if (i == 0xff) {
        actor = gWorld->player;
    } else {
        actor = ScriptGroup_GetActor(*(u8 **) (*(u8 **) (context + 4) + 0x28) + i * 8, j);
    }
    if (actor == NULL) {
        return;
    }
    CAnimationControllerParams_Ctor(frame);
    CAttachObjectControllerParams_Ctor(frame + 0x3c);
    CAttachedObjAnimControllerParams_Ctor(frame + 0x60);
    CRunScriptControllerParams_Ctor(frame + 0x78);
    ((CRunScriptControllerParams *) (frame + 0x78))->scriptId = params[2];
    Actor_PushController(actor, 0x30, frame + 0x78, 0);
    Actor_PushController(actor, 0x22, frame + 0x3c, 0);
    ((CAnimationControllerParams *) frame)->animId  = 0x7e;
    ((CAnimationControllerParams *) frame)->soundId = 0x187;
    *(void **) (frame + 0x20)                       = actor;
    Actor_PushController(actor, 3, frame, 0);
    ((CAttachedObjAnimControllerParams *) (frame + 0x60))->looping = 1;
    ((CAttachedObjAnimControllerParams *) (frame + 0x60))->animId  = 0x7e;
    Actor_PushController(actor, 0x23, frame + 0x60, 0);
    ((CAttachedObjAnimControllerParams *) (frame + 0x60))->looping = 1;
    ((CAttachedObjAnimControllerParams *) (frame + 0x60))->animId  = 0xc9;
    Actor_PushController(actor, 0x23, frame + 0x60, 0);
    ((CAnimationControllerParams *) frame)->soundId = -1;
    ((CAnimationControllerParams *) frame)->animId  = 0x7d;
    Actor_PushController(actor, 3, frame, 0);
    ((CAttachedObjAnimControllerParams *) (frame + 0x60))->animId  = 200;
    ((CAttachedObjAnimControllerParams *) (frame + 0x60))->looping = 0;
    Actor_PushController(actor, 0x23, frame + 0x60, 0);
    ((CAttachObjectControllerParams *) (frame + 0x3C))->unk_10 = 0x11b;
    ((CAttachObjectControllerParams *) (frame + 0x3C))->animId = 0x7d;
    Actor_PushController(actor, 0x22, frame + 0x3c, 0);
    ((CAnimationControllerParams *) frame)->soundId = -1;
    ((CAnimationControllerParams *) frame)->animId  = 0x7a;
    Actor_PushController(actor, 3, frame, 0);
    ((CAnimationControllerParams *) frame)->soundId = 0x17b;
    ((CAnimationControllerParams *) frame)->animId  = 0x79;
    Actor_PushController(actor, 3, frame, 0);
    ControllerParams_Dtor(frame + 0x78);
    ControllerParams_Dtor(frame + 0x60);
    ControllerParams_Dtor(frame + 0x3c);
    ControllerParams_Dtor(frame);
}
