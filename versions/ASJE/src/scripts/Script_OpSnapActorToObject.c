/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
extern u8 gWorld;
u8 *ScriptGroup_GetActor(u8 *a, u8 b);
u8 *World_FindActor(u8 *a, s32 b, s32 c);
void Actor_PlayAnim(u8 *a, s32 b, s32 c, s32 d, s32 e);

/* Script command 0x4F: places an actor at the position and rotation of room object 0x24, then plays animation 0x28
 * on that object. */
void Script_OpSnapActorToObject(u8 *context, u8 *params) {
    volatile s32 tmp[12];
    CActor *actor;
    CActor *target;
    u8 *targetPos;
    u8 *targetRot;
    s32 groupIndex;
    u8 actorIndex;
    s32 v;
    s32 posChanged;
    s32 sameRot;
    s32 sameXY;

    groupIndex = params[0];
    actorIndex = params[1];
    if (groupIndex == 0xff) {
        actor = (*(GameWorld **) &gWorld)->player;
    } else {
        ((u8 *) actor) = ScriptGroup_GetActor(*(u8 **) (*(u8 **) (context + 4) + 0x28) + groupIndex * 8, actorIndex);
    }
    ((u8 *) target) = World_FindActor(*(u8 **) &gWorld, 0xb, 0x24);
    if (actor == 0) {
        return;
    }
    if (target == 0) {
        return;
    }
    targetPos = (u8 *) &target->pos.x;
    if ((v = actor->pos.x, tmp[0] = v, target->pos.x != v) || (v = actor->pos.y, tmp[1] = v, *(s32 *) (targetPos + 4) != v) ||
        (v = actor->pos.z, tmp[2] = v, *(s32 *) (targetPos + 8) != v)) {
        posChanged = 1;
    } else {
        posChanged = 0;
    }
    if (posChanged != 0) {
        v                     = *(s32 *) targetPos;
        tmp[3]                = v;
        actor->pos.x          = v;
        v                     = *(s32 *) (targetPos + 4);
        tmp[4]                = v;
        actor->pos.y          = v;
        v                     = *(s32 *) (targetPos + 8);
        tmp[5]                = v;
        actor->pos.z          = v;
        actor->transformDirty = 1;
    }
    sameXY = sameRot = 0;
    targetRot        = (u8 *) &target->rot.x;
    v                = actor->rot.x;
    tmp[6]           = v;
    if (target->rot.x == v) {
        v      = actor->rot.y;
        tmp[7] = v;
        if (*(s32 *) (targetRot + 4) == v) {
            sameXY = 1;
        }
    }
    if (sameXY != 0) {
        v      = actor->rot.z;
        tmp[8] = v;
        if (*(s32 *) (targetRot + 8) == v) {
            sameRot = 1;
        }
    }
    if (sameRot == 0) {
        v                     = *(s32 *) targetRot;
        tmp[9]                = v;
        actor->rot.x          = v;
        v                     = *(s32 *) (targetRot + 4);
        tmp[10]               = v;
        actor->rot.y          = v;
        v                     = *(s32 *) (targetRot + 8);
        tmp[11]               = v;
        actor->rot.z          = v;
        actor->transformDirty = 1;
    }
    Actor_PlayAnim(((u8 *) target), 0x28, 0, 1, 0);
}
