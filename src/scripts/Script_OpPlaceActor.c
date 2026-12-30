/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern GameWorld *gWorld;
extern u8 *ScriptGroup_GetActor(s32, s32);
extern void Script_GetAngleFromCode(s32 *, u8);
extern void World_PlaceOnGround(void *, void *);

typedef struct {
    s32 o0, o4;
    s32 c78, c7c, c80;
    s32 t14, t18, t1c, t20, t24, t28, t2c, t30, t34, t38, t3c, t40;
    s32 v44, v48, v4c, v50, v54, v58;
} FR;

/* Script command 0x0D: places actor (p6,p7) at the s16 position p0, with angle p8 (1 to 4), and registers it in
 * the room. */
void Script_OpPlaceActor(u8 *context, u8 *params) {
    FR f;
    CActor *actor;
    s32 ok5, ok3, ne;

    u32 groupIndex = params[6];
    u32 actorIndex = params[7];
    if (groupIndex == 0xFF) {
        actor = gWorld->player;
    } else {
        ((u8 *) actor) = ScriptGroup_GetActor(*(s32 *) (*(u8 **) (context + 4) + 0x28) + groupIndex * 8, actorIndex);
    }
    if (actor == NULL) {
        return;
    }
    f.v44 = (s32) * (s16 *) (params + 0) << 0xC;
    f.v48 = (s32) * (s16 *) (params + 2) << 0xC;
    f.v4c = (s32) * (s16 *) (params + 4) << 0xC;
    if (f.v44 != (f.c78 = actor->pos.x) || f.v48 != (f.c7c = actor->pos.y) || f.v4c != (f.c80 = actor->pos.z)) {
        ne = 1;
    } else {
        ne = 0;
    }
    if (ne != 0) {
        actor->pos.x          = f.v44;
        f.t14                 = f.v48;
        actor->pos.y          = f.v48;
        f.t18                 = f.v4c;
        actor->pos.z          = f.v4c;
        actor->transformDirty = 1;
    }
    Script_GetAngleFromCode(&f.o0, params[8]);
    ok5   = 0;
    f.o4  = f.o0;
    ok3   = 0;
    f.t40 = actor->rot.x;
    f.t1c = f.t40;
    f.v50 = f.t40;
    f.t20 = f.o0;
    f.v54 = f.o0;
    f.t24 = actor->rot.z;
    f.v58 = f.t24;
    f.t28 = f.t40;
    if (f.t40 == f.t28) {
        f.t2c = actor->rot.y;
        if (f.o0 == f.t2c) {
            ok3 = 1;
        }
    }
    if (ok3 != 0) {
        f.t30 = actor->rot.z;
        if (f.v58 == f.t30) {
            ok5 = 1;
        }
    }
    if (ok5 == 0) {
        f.t34                 = f.v50;
        actor->rot.x          = f.v50;
        f.t38                 = f.v54;
        actor->rot.y          = f.v54;
        f.t3c                 = f.v58;
        actor->rot.z          = f.v58;
        actor->transformDirty = 1;
    }
    World_PlaceOnGround(gWorld, actor);
}
