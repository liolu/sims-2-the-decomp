/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    volatile s32 t1;
    volatile s32 v[3];
    volatile s32 old[3];
    volatile s32 nw[3];
    volatile s32 t2;
    s32 cur[3];
} FR;

void *ScriptGroup_GetActor(s32, s32);
void Script_GetAngleFromCode(s32 *, u8);
extern GameWorld *gWorld;

/* Script command 0x0C: turns actor (p0,p1); p2 is 1 = 45 deg, 2 = 90 deg, 3 = 180 deg, 4 = 270 deg. */
void Script_OpSetActorAngle(u8 *context, u8 *params) {
    s32 angle;
    FR fr;
    CActor *actor;
    u8 groupIndex;
    u8 actorIndex;
    s32 x;
    s32 a;
    s32 c;
    s32 unchanged;
    s32 sameXY;
    s32 v1;

    groupIndex = params[0];
    actorIndex = params[1];
    if (groupIndex == 0xFF) {
        actor = gWorld->player;
    } else {
        actor = ScriptGroup_GetActor(*(s32 *) (*(u8 **) (context + 4) + 0x28) + groupIndex * 8, actorIndex);
    }
    if (actor == 0) {
        return;
    }
    Script_GetAngleFromCode(&angle, params[2]);
    x         = angle;
    fr.t1     = x;
    a         = actor->rot.x;
    fr.t2     = a;
    fr.v[0]   = a;
    fr.cur[0] = a;
    fr.v[1]   = x;
    fr.cur[1] = x;
    c         = actor->rot.z;
    fr.v[2]   = c;
    fr.cur[2] = c;
    unchanged = 0;
    sameXY    = 0;
    if ((v1 = actor->rot.x, fr.old[0] = v1, fr.cur[0] == v1)) {
        if ((v1 = actor->rot.y, fr.old[1] = v1, fr.cur[1] == v1)) {
            sameXY = 1;
        }
    }
    if (sameXY != 0) {
        if ((v1 = *(volatile s32 *) ((u8 *) &actor->rot.z), fr.old[2] = v1, fr.cur[2] == v1)) {
            unchanged = 1;
        }
    }
    if (unchanged != 0) {
        return;
    }
    fr.nw[0]              = fr.cur[0];
    actor->rot.x          = fr.cur[0];
    fr.nw[1]              = fr.cur[1];
    actor->rot.y          = fr.cur[1];
    fr.nw[2]              = fr.cur[2];
    actor->rot.z          = fr.cur[2];
    actor->transformDirty = 1;
}
