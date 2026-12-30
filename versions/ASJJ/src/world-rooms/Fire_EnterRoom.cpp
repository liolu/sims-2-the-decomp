/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Thing {
    u8 pad[0x78];
    Vec3 pos;
    u8 pad2[0xdc - 0x84];
    u8 dirty;
};

struct Clock {
    u8 pad[0x10];
    s32 h;
    s32 m;
    s32 s;
};

struct Elem {
    u8 pad[0x54];
    s32 count;
};

struct Mgr {
    Elem elems[1];
};

struct Game {
    u8 pad[0x4200];
    Mgr mgr;
    u8 pad2[0x47f0 - 0x41f8 - sizeof(Mgr)];
    Clock clock;
};

struct Ctx {
    u8 pad[0xf4];
    s32 id;
};

struct Room {
    s32 cur;
    u8 c[8];
    s32 t[7];
};

extern "C" {
extern Game *gState;
extern Ctx *gWorld;
s32 FX_ModS32(s32, s32);
s32 Hotel_FindGuestRoom(s32);
s32 Hotel_TrashObject(Mgr *, s32, s32);
s32 World_GetZoneCount(Ctx *, s32);
s32 Random_GetRange(s32, s32);
void *World_GetZone(Ctx *, s32, u8);
void Zone_GetRandomPoint(void *, Vec3 *);
void *Mem_New(s32, s32, s32);
Thing *CActorObject_CtorFromId(void *, s32);
void World_PlaceOnGround(Ctx *, Thing *);

/* On entering room id: removes one flame per 600 elapsed seconds (a fire going out by itself destroys a piece of
 * furniture), then places the room's Fire objects (0x104). */
void Fire_EnterRoom(Room *fires, s32 id) {
    s32 slot;
    s32 elapsed;
    s32 burned;
    s32 now;
    u8 i;
    s32 guestRoom;
    s32 attempts;
    Elem *roomData;
    s32 h, m, s;
    Clock *c;
    u8 k;
    s32 lastZone;
    u8 *bytes;
    s32 zoneCount;

    now = 0x80000000;
    c   = &gState->clock;
    h   = c->h;
    s   = c->s;
    m   = c->m;
    if (now < 0) {
        now -= FX_ModS32(now + 0x80000000, 86400);
    } else {
        now -= FX_ModS32(now, 86400);
    }
    now += s + (m * 60 + h * 3600);

    slot = -1;
    switch (id) {
        case 0x12:
            slot = 0;
            break;
        case 0xf:
            slot = 1;
            break;
        case 8:
            slot = 2;
            break;
        case 0x1d:
            slot = 3;
            break;
        case 0x14:
            slot = 4;
            break;
        case 10:
            slot = 5;
            break;
        case 6:
            slot = 6;
            break;
    }
    fires->cur = slot;

    for (i = 0; i < 7; i++) {
        if (fires->c[i] != 0 && i <= 5) {
            elapsed = now - fires->t[i];
            burned  = 0;
            if (elapsed >= 600) {
                burned = 1;
                while (elapsed >= 600) {
                    elapsed -= 600;
                    if (fires->c[i] != 0) {
                        fires->c[i]--;
                        if (fires->c[i] == 0) {
                            guestRoom = Hotel_FindGuestRoom(i);
                            if (guestRoom != -1 && i != gWorld->id) {
                                roomData = &gState->mgr.elems[guestRoom];
                                attempts = 5;
                                while (attempts--) {
                                    if (Hotel_TrashObject(&gState->mgr, guestRoom, Random_GetRange(0, roomData->count - 1))) {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (burned) {
                Clock *c;
                s32 h, m, s;
                s32 v = fires->t[i];
                c     = &gState->clock;
                s     = c->s;
                m     = c->m;
                h     = c->h;
                if (v < 0) {
                    fires->t[i] -= FX_ModS32(v + 0x80000000, 86400);
                } else {
                    fires->t[i] -= FX_ModS32(v, 86400);
                }
                fires->t[i] += s + (m * 60 + h * 3600);
            }
        }
    }

    if (slot == -1) {
        return;
    }
    zoneCount = World_GetZoneCount(gWorld, 2);
    if (zoneCount <= 0) {
        return;
    }
    k     = 0;
    bytes = (u8 *) fires + slot;
    if (k >= bytes[4]) {
        return;
    }
    lastZone = zoneCount - 1;
    do {
        Vec3 v;
        Thing *t;
        void *q = World_GetZone(gWorld, 2, Random_GetRange(0, lastZone));
        v.x.v   = 0;
        v.y.v   = 0;
        v.z.v   = 0;
        Zone_GetRandomPoint(q, &v);
        t = (Thing *) Mem_New(0x214, 3, 4);
        if (t != 0) {
            t = CActorObject_CtorFromId(t, 0x104);
        }
        if (v != t->pos) {
            t->pos   = v;
            t->dirty = 1;
        }
        World_PlaceOnGround(gWorld, t);
        k++;
    } while (k < bytes[4]);
}
}
