/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_KillByType(void *, M2C_UNK, M2C_UNK);
s32 CControllerManager_HasController(void *, M2C_UNK, void *);
M2C_UNK Actor_FaceActor(void *, s32, M2C_UNK);
M2C_UNK Actor_PlayAnim(void *, u16, M2C_UNK, M2C_UNK, s32);
M2C_UNK CControllerManager_SendMessage(void *, M2C_UNK, s8 *, M2C_UNK);
M2C_UNK ScriptSet_RunScript(s32, u8);
void *CScene_GetScripts(s32);
M2C_UNK ModelAnim_SetLastFrame(void *);
M2C_UNK ModelAnim_StopExtras(void *);
M2C_UNK Sound_PlayAt(s32, void *);
extern u8 gState;
extern GameWorld *gWorld;

/* Waits for delay +0x30, plays animation +0x48 and its sound, then at the end sends message 4, runs script +0x4A
 * and finishes. */
void CAnimationController_Update(u8 *self) {
    u8 fr[16];
    s32 delay;
    s32 soundDelay;
    u8 scriptId;
    enum {
        Z0 = 0
    } z;
    s32 t3;

    delay                                       = ((CAnimationController *) self)->startDelay;
    ((CAnimationController *) self)->startDelay = delay - 1;
    if (delay > 0) {
        return;
    }
    if (((CAnimationController *) self)->showActor != 0) {
        ((CAnimationController *) self)->targetActor->flags = (u32) ((CAnimationController *) self)->targetActor->flags | 1;
    }
    if (((CAnimationController *) self)->faceTarget != 0) {
        Actor_FaceActor(((CAnimationController *) self)->targetActor, ((CAnimationController *) self)->faceTarget, 0);
    }
    switch ((u8) ((CAnimationController *) self)->step) {
        case 0:
            if (((CAnimationController *) self)->unk_1A != 0) {
                if (((CAnimationController *) self)->stopExtras != 0) {
                    ModelAnim_StopExtras((u8 *) &((CAnimationController *) self)->targetActor->model);
                }
                if (((CAnimationController *) self)->animId != 0x135) {
                    Actor_PlayAnim(((CAnimationController *) self)->targetActor, ((CAnimationController *) self)->animId,
                                   (((CAnimationController *) self)->looping != 0),
                                   (((CAnimationController *) self)->unk_4C != 0),
                                   (((CAnimationController *) self)->reversed != 0));
                    if (((CAnimationController *) self)->jumpToLastFrame != 0) {
                        ModelAnim_SetLastFrame((u8 *) &((CAnimationController *) self)->targetActor->model);
                    }
                }
                if (((CAnimationController *) self)->animId == 0x135 || ((CAnimationController *) self)->looping != 0 ||
                    ((CAnimationController *) self)->unk_4E != 0) {
                    ((CAnimationController *) self)->finished = 1;
                }
                if (((CAnimationController *) self)->soundId != -1) {
                    soundDelay                                  = ((CAnimationController *) self)->soundDelay;
                    ((CAnimationController *) self)->soundDelay = soundDelay - 1;
                    if (soundDelay == 0) {
                        Sound_PlayAt(((CAnimationController *) self)->soundId,
                                     (u8 *) &((CAnimationController *) self)->targetActor->pos.x);
                    }
                }
            }
            ((CAnimationController *) self)->step = 1;
            break;
        case 1:
            if (((CAnimationController *) self)->looping == 0) {
                if (((CAnimationController *) self)->soundId != -1) {
                    soundDelay                                  = ((CAnimationController *) self)->soundDelay;
                    ((CAnimationController *) self)->soundDelay = soundDelay - 1;
                    if (soundDelay == 0) {
                        Sound_PlayAt(((CAnimationController *) self)->soundId,
                                     (u8 *) &((CAnimationController *) self)->targetActor->pos.x);
                    }
                }
                if (((u32) (*(u16 *) (((u8 *) ((CAnimationController *) self)->targetActor) + 0x100 + 0xF8) << 31) >> 31) ==
                    1) {
                    if (((CAnimationController *) self)->sendEndMessage == 1) {
                        fr[0] = 0;
                        CControllerManager_SendMessage(((u8 *) ((CAnimationController *) self)->targetActor) + 0x128, 4,
                                                       (s8 *) fr, 2);
                    }
                    if (CControllerManager_HasController(((u8 *) ((CAnimationController *) self)->targetActor) + 0xE0, 4,
                                                         self) != 0) {
                        CControllerManager_KillByType(((u8 *) ((CAnimationController *) self)->targetActor) + 0xE0, 4, 1);
                    }
                    scriptId = ((CAnimationController *) self)->endScriptId;
                    if (scriptId != 0) {
                        ScriptSet_RunScript((s32) (*(u8 **) ((u8 *) CScene_GetScripts((s32) gWorld->scene) + 4) + 0x24),
                                            scriptId);
                    }
                    ((CAnimationController *) self)->finished = 1;
                }
            }
            break;
        default:
            break;
    }
    if (((CAnimationController *) self)->targetActor != gWorld->player) {
        return;
    }
    z                          = 0;
    *(volatile s32 *) (fr + 4) = z; // volatile: dead stack store kept by the target
    *(volatile s32 *) (fr + 8) = z; // volatile: dead stack store kept by the target
    if (((CAnimationController *) self)->unk_44 != z) {
        t3                                           = *(volatile s32 *) ((u8 *) &((CAnimationController *) self)
                                    ->unk_44); // volatile: target reloads self+0x44 after the compare
        *(volatile s32 *) (fr + 12)                  = t3; // volatile: stack store kept by the target
        *(s32 *) (*(u8 **) &gState + 0x2000 + 0x178) = t3;
    }
    t3 = ((CAnimationController *) self)->unk_3C;
    if (t3 == -1) {
        return;
    }
    {
        u8 *d1               = *(u8 **) &gState;
        s32 k                = 0x216c;
        s32 t2               = ((CAnimationController *) self)->unk_40;
        u8 *gq               = d1 + k;
        *(s32 *) (gq + 0x6C) = t3;
        *(s32 *) (gq + 0x70) = t2;
    }
}
