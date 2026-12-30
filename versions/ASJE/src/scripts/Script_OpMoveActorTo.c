/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameWorld *gWorld;

s32 CControllerManager_HasController(void *a, s32 b, s32 c, u8 d);
void CControllerManager_KillByType(void *a, s32 b, s32 c);
void Actor_PushController(void *a, s32 b, void *c, s32 d);
void ControllerParams_Dtor(void *a);
void CWaypointControllerParams_Ctor(void *a);
void CScriptControllerParams_Ctor(void *a);
void *ScriptGroup_GetActor(s32 a, s32 b);

typedef enum {
    MK = 0x3000
} MKE;
typedef enum {
    ONE = 1
} ONEE;

/* Script command 0x1B: makes actor (p6,p7) walk to the s16 position p0, then runs script p8; p9 = animation (0x3F
 * run). */
void Script_OpMoveActorTo(void *context, u8 *params) {
    u8 *paramBytes = params;
    CActor *actor;
    u8 fr[0x94];
    s32 cz;
    s32 cy;
    s32 cx;
    s32 k;
    u8 actorIndex;
    u8 scriptId;
    ONEE one;

    actorIndex = paramBytes[7];
    if (paramBytes[6] == 0xFF) {
        actor = gWorld->player;
    } else {
        actor = ScriptGroup_GetActor(*(s32 *) (*(u8 **) ((u8 *) context + 4) + 0x28) + paramBytes[6] * 8, actorIndex);
    }
    if (actor == NULL) {
        return;
    }
    *(s32 *) (fr + 0x30) = ((s16 *) paramBytes)[0] << 12;
    *(s32 *) (fr + 0x34) = ((s16 *) paramBytes)[1] << 12;
    *(s32 *) (fr + 0x38) = ((s16 *) paramBytes)[2] << 12;

    if (actor->type == 1) {
        CWaypointControllerParams_Ctor(fr + 0x3C);
        k                                                          = 0x8000;
        cx                                                         = *(s32 *) (fr + 0x30);
        cy                                                         = *(s32 *) (fr + 0x34);
        cz                                                         = *(s32 *) (fr + 0x38);
        *(s32 *) (fr + 0x14)                                       = cx;
        ((CWaypointControllerParams *) (fr + 0x3C))->unk_10        = cx;
        *(s32 *) (fr + 0x18)                                       = cy;
        ((CWaypointControllerParams *) (fr + 0x3C))->unk_14        = cy;
        *(s32 *) (fr + 0x1C)                                       = cz;
        ((CWaypointControllerParams *) (fr + 0x3C))->unk_18        = cz;
        *(s32 *) (fr + 0x00)                                       = k;
        *(s32 *) (fr + 0x08)                                       = k;
        ((CWaypointControllerParams *) (fr + 0x3C))->arrivalRadius = k;
        ((CWaypointControllerParams *) (fr + 0x3C))->unk_30        = paramBytes[8];
        ((CWaypointControllerParams *) (fr + 0x3C))->walkAnim      = paramBytes[9];
        if (((CWaypointControllerParams *) (fr + 0x3C))->walkAnim == 0x3F) {
            MKE m                = MK;
            s64 p                = (s64) (((CWaypointControllerParams *) (fr + 0x3C))->speed) * m + 0x800;
            s32 q                = (s32) (p >> 12);
            *(s32 *) (fr + 0x04) = m;
            *(s32 *) (fr + 0x0C) = m;
            *(s32 *) (fr + 0x10) = q;
            *(s32 *) (fr + 0x20) = q;
            ((CWaypointControllerParams *) (fr + 0x3C))->speed = q;
        }
        Actor_PushController(actor, 0x1B, fr + 0x3C, 0);
        ControllerParams_Dtor(fr + 0x3C);
        return;
    }

    CScriptControllerParams_Ctor(fr + 0x70);
    one                                                    = ONE;
    cx                                                     = *(s32 *) (fr + 0x30);
    cy                                                     = *(s32 *) (fr + 0x34);
    cz                                                     = *(s32 *) (fr + 0x38);
    ((CScriptControllerParams *) (fr + 0x70))->mode        = one;
    *(s32 *) (fr + 0x24)                                   = cx;
    ((CScriptControllerParams *) (fr + 0x70))->targetX     = cx;
    *(s32 *) (fr + 0x28)                                   = cy;
    ((CScriptControllerParams *) (fr + 0x70))->targetY     = cy;
    *(s32 *) (fr + 0x2C)                                   = cz;
    ((CScriptControllerParams *) (fr + 0x70))->targetZ     = cz;
    ((CScriptControllerParams *) (fr + 0x70))->unk_1C      = gWorld->player;
    scriptId                                               = paramBytes[8];
    ((CScriptControllerParams *) (fr + 0x70))->endScriptId = scriptId;
    if (CControllerManager_HasController((u8 *) actor + 0xE0, 0x18, 0, scriptId) != 0) {
        CControllerManager_KillByType((u8 *) actor + 0xE0, 0x18, 1);
    }
    Actor_PushController(actor, 0x18, fr + 0x70, 0);
    ControllerParams_Dtor(fr + 0x70);
}
