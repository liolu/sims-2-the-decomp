/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern "C" {
s32 World_GetZone(s32, s32, s32);
s32 World_GetZoneCount(s32, s32);
s32 Random_GetRange(s32, s32);
void Zone_GetRandomPoint(s32, s32 *);
u8 *Mem_New(s32, s32, s32);
u8 *CActorObject_CtorFromId(u8 *, s32);
void World_PlaceOnGround(s32, u8 *);
u8 *World_FindNearestActor(s32, u8 *, s32, s32, s32, s32, s32);
void CShapeSphere_Ctor(void *);
s32 CObjBgCollision_GetMainShape(void *);
extern s32 gWorld;
}

struct Q {
    virtual s32 f0(s32);
};

struct M {
    virtual void f0();
    virtual void f1();
};

static inline s32 Ne(s32 *p, u8 *m, u8 *F) {
    if (p[0] != (*(s32 *) (F + 0x18) = *(s32 *) (m + 0x78)) || p[1] != (*(s32 *) (F + 0x1c) = *(s32 *) (m + 0x7c)) ||
        p[2] != (*(s32 *) (F + 0x20) = *(s32 *) (m + 0x80))) {
        return 1;
    }
    return 0;
}

/* Looks in five tries for a free position in a zone of type 0 (0x11 if useAltZone is non-zero), testing the spot
 * with a temporary object 0x101, and writes it to outPos. */
extern "C" void Room_FindFreeSpawnPoint(s32 *outPos, s32 useAltZone) {
    u8 frame[0x50];
    s32 zoneType;
    s32 area;
    s32 tries;
    u8 *blocker;
    u8 *probe;
    s32 shape;
    s32 v;

    zoneType = 0;
    if (useAltZone != 0) {
        zoneType = 0x11;
    }
    if (World_GetZone(gWorld, zoneType, 0) == 0) {
        return;
    }
    area = World_GetZone(gWorld, zoneType, (u8) Random_GetRange(0, (u8) (World_GetZoneCount(gWorld, zoneType) - 1)));
    Zone_GetRandomPoint(area, outPos);
    probe = Mem_New(0x214, 3, 4);
    if (probe != NULL) {
        probe = CActorObject_CtorFromId(probe, 0x101);
    }
    tries = 5;
    do {
        Zone_GetRandomPoint(area, outPos);
        if (Ne(outPos, probe, frame)) {
            v                                        = outPos[0];
            *(s32 *) (frame + 0x24)                  = v;
            ((CActorObject *) probe)->pos.x          = v;
            v                                        = outPos[1];
            *(s32 *) (frame + 0x28)                  = v;
            ((CActorObject *) probe)->pos.y          = v;
            v                                        = outPos[2];
            *(s32 *) (frame + 0x2c)                  = v;
            ((CActorObject *) probe)->pos.z          = v;
            ((CActorObject *) probe)->transformDirty = 1;
        }
        World_PlaceOnGround(gWorld, probe);
        *(s32 *) (frame + 0x0) = 0x384000;
        blocker                = World_FindNearestActor(gWorld, probe, -1, -1, 0x384000, -1, 1);
        if (blocker == NULL) {
            break;
        }
        CShapeSphere_Ctor(frame + 0x30);
        v                       = outPos[0];
        *(s32 *) (frame + 0xc)  = v;
        *(s32 *) (frame + 0x34) = v;
        v                       = outPos[1];
        *(s32 *) (frame + 0x10) = v;
        *(s32 *) (frame + 0x38) = v;
        v                       = outPos[2];
        *(s32 *) (frame + 0x14) = v;
        *(s32 *) (frame + 0x3c) = v;
        *(u8 *) (frame + 0x44)  = 0;
        *(u8 *) (frame + 0x42)  = 1;
        *(s32 *) (frame + 0x4)  = 0x4000;
        *(s32 *) (frame + 0x8)  = 0x4000;
        *(s32 *) (frame + 0x48) = 0x4000;
        shape                   = CObjBgCollision_GetMainShape(blocker + 0x24);
        if (shape != 0) {
            if (((Q *) (frame + 0x30))->f0(shape) == 0) {
                break;
            }
        }
    } while (--tries > 0);
    ((CActorObject *) probe)->flags &= ~1;
    if (probe != NULL) {
        ((M *) probe)->f1();
    }
}
