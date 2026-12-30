/* compiler: 1.2/sp2p3 */
#include "classes.h"

extern s32 gWorld;

s32 World_GetZoneCount(s32 a, s32 b);
s32 Random_GetRange(s32 a, s32 b);
s32 World_GetZone(s32 a, s32 b, u8 c);
void Zone_GetRandomPoint(s32 a, s32 *b);
u8 *Mem_New(s32 a, s32 b, s32 c);
u8 *CActorObject_CtorFromId(u8 *a, s32 b);

/* Adds a flame to counter slot (0 to 6, 10 at most) and, if it is the current room, creates the Fire object 0x104
 * at a type 2 point. */
void Fire_AddFlame(u8 *fires, s32 slot) {
    volatile s32 scratch[6];
    s32 loc[3];
    u8 *counts;
    CActorObject *flame;
    u8 flames;
    s32 zoneCount;
    s32 zone;
    s32 oldX;
    s32 oldY;
    s32 oldZ;
    s32 moved;

    counts = fires + 4;
    flames = counts[slot];
    if ((u32) flames >= 0xA) {
        return;
    }
    counts[slot] = flames + 1;
    if (slot != *(s32 *) fires) {
        return;
    }
    zoneCount = World_GetZoneCount(gWorld, 2);
    if (zoneCount <= 0) {
        return;
    }
    zone   = World_GetZone(gWorld, 2, (u8) Random_GetRange(0, zoneCount - 1));
    loc[0] = 0;
    loc[1] = 0;
    loc[2] = 0;
    Zone_GetRandomPoint(zone, loc);
    ((u8 *) flame) = Mem_New(0x214, 3, 4);
    if (flame != 0) {
        ((u8 *) flame) = CActorObject_CtorFromId(((u8 *) flame), 0x104);
    }
    oldX       = flame->pos.x;
    scratch[0] = oldX;
    if (loc[0] != oldX || (oldY = flame->pos.y, scratch[1] = oldY, loc[1] != oldY) ||
        (oldZ = flame->pos.z, scratch[2] = oldZ, loc[2] != oldZ)) {
        moved = 1;
    } else {
        moved = 0;
    }
    if (moved == 0) {
        return;
    }
    scratch[3]            = loc[0];
    flame->pos.x          = loc[0];
    scratch[4]            = loc[1];
    flame->pos.y          = loc[1];
    scratch[5]            = loc[2];
    flame->pos.z          = loc[2];
    flame->transformDirty = 1;
}
