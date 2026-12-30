/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
typedef struct Vec3_02038b00 {
    s32 x;
    s32 y;
    s32 z;
} Vec3_02038b00;
typedef struct Vec2_02038b00 {
    s32 x;
    s32 y;
} Vec2_02038b00;
typedef struct Params02038b00 {
    u8 unk0[0x10];
    Vec3_02038b00 pos;
    u8 unk1C[8];
    s32 scale;
    u8 unk28[6];
    u8 flag;
    u8 unk2F[9];
} Params02038b00;
extern "C" u8 *Actor_FindNearestUsePoint(s32, void *);
extern "C" void CUseObjectController_QueueSequence(void *, s32);
extern "C" void CWaypointControllerParams_Ctor(Params02038b00 *);
extern "C" void Actor_PushController(s32, s32, Params02038b00 *, void *);
extern "C" void ControllerParams_Dtor(void *);

/* Finds the use point closest to the object at +0x5C, queues the use sequence, then walks the character to that
 * point. */
extern "C" void CUseObjectController_OnActivate(u8 *self) {
    volatile Vec2_02038b00 scaleCopy;
    volatile Vec3_02038b00 posCopy;
    Params02038b00 walkParams;
    u8 *usePoint;
    s32 coord;
    usePoint = Actor_FindNearestUsePoint((s32) ((CUseObjectController *) self)->targetObject,
                                         (u8 *) &((CUseObjectController *) self)->actor->pos.x);
    CUseObjectController_QueueSequence(self, *(s16 *) (usePoint + 0x10));
    CWaypointControllerParams_Ctor(&walkParams);
    coord            = *(s32 *) (usePoint + 4);
    posCopy.x        = coord;
    walkParams.pos.x = coord;
    coord            = *(s32 *) (usePoint + 8);
    posCopy.y        = coord;
    walkParams.pos.y = coord;
    coord            = *(s32 *) (usePoint + 0xC);
    posCopy.z        = coord;
    walkParams.pos.z = coord;
    scaleCopy.x      = 0x2000;
    scaleCopy.y      = 0x2000;
    walkParams.scale = 0x2000;
    walkParams.flag  = 1;
    Actor_PushController((s32) ((CUseObjectController *) self)->actor, 0x1B, &walkParams, self);
    ControllerParams_Dtor(&walkParams);
}
