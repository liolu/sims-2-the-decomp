/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 FX_Div(s32, s32);
s64 _ll_sdiv(s64, s64);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 &operator/=(s32 b) {
        *this = Fx32(FX_Div(v, b));
        return *this;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
    Vec3(const Vec3 &b) {
        Copy(b);
    }
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 &operator/=(s32 b) {
        x /= b;
        y /= b;
        z /= b;
        return *this;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Rot {
    Fx32 x, y, z;
    Rot() {}
    Rot(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    void Copy(const Rot &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Rot &operator=(const Rot &b) {
        Copy(b);
        return *this;
    }
    bool operator==(const Rot &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
    bool operator!=(const Rot &b) const {
        return !(*this == b);
    }
};

struct Ent {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 kind;
    u8 padc[0x78 - 0xc];
    Vec3 pos;
    Rot rot;
    Vec3 scale;
    s32 mtx[16];
    u8 dirty;
    u8 paddd[0x148 - 0xdd];
    u8 f148;

    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPosDirect(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
    void SetPosY(Fx32 y) {
        Vec3 p(pos.x, y, pos.z);
        SetPos(p);
    }
    void ApplyRot(const Rot &r) {
        if (r != rot) {
            rot   = r;
            dirty = 1;
        }
    }
    void ApplyRotY(const Fx32 &ry) {
        ApplyRot(Rot(rot.x, ry, rot.z));
    }
    void SetRotY(Fx32 ry) {
        ApplyRotY(ry);
    }
};

struct Hit {
    u8 pad0[0x19];
    u8 f19;
};

struct World {
    u8 pad0[0xf4];
    s32 place;
};

struct Sim {
    u8 pad0[4];
    s32 place;
    u8 pad8[0x2c - 8];
};

struct Clock {
    u8 pad0[0xc];
    s32 day;
    s32 hour;
};

struct Glob {
    u32 flags;
    u32 bits[(0x21dc - 4) / 4];
    Sim sims[1];
    u8 pad2208[0x47f0 - 0x2208];
    Clock clock;

    Clock *GetClock() {
        return &clock;
    }
};

struct List {
    u8 pad[0x34];
};

/* spawn record read from the level data; the bytes from 8 on depend on the type */
struct Rec {
    s16 x, y, z;
    u8 type;
    u8 f7;
    union {
        s16 angle;
        u16 size;
        u8 b8[2];
    };
    u8 fa;
    u8 fb;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 f13;
};

extern "C" {
extern World *gWorld;
extern Glob *gState;
extern s32 gScreen;
extern List gActorLists[];
extern u8 gRoomLights;
extern u16 data_0212fb88[];

Ent *Mem_New(s32, s32, s32);
Ent *CActorCharacter_Ctor(Ent *, s32);
Ent *CActorObject_CtorFromId(Ent *, s32);
Ent *CActorMapExit_Ctor(Ent *, s32, s32);
Ent *CActorScriptVarMonitor_Ctor(Ent *, u8, u8, bool);
void CActorScriptVarMonitor_WaitForFlag(Ent *, s16);
void World_PlaceOnGround(World *, Ent *);
Hit *World_AddZone(World *, Vec3, Vec3, s32);
void ZoneTrigger_SetScript(Hit *, u8, u8, u8);
void ZoneExit_SetDestination(Hit *, u8, u8);
void ZoneExit_SetDoor(Hit *, Ent *);
void CListManager_Remove(List *, Ent *);
void CListManager_AddHead(List *, Ent *);
void Light_Create(void *, Vec3, Vec3, Fx32, Fx32);
void Sound_PlayAt(s32, const Vec3 *);
}

static inline Fx32 DegToRad(Fx32 a) {
    return Fx32(_ll_sdiv((s64) a.v * 0x3243, 0xb4000));
}

static inline void Move(Ent *e, const Vec3 &p) {
    e->SetPos(p);
}

static inline void MoveDirect(Ent *e, const Vec3 &p) {
    e->SetPosDirect(p);
}

static inline void MoveY(Ent *e, const Fx32 &y) {
    e->SetPosY(y);
}

/* Creates the object of one spawn record, according to its type. Returns the new actor, or 0 when the record only
   adds a trigger box or a sound, or when its conditions (flag, day, 8 hour slot) are not met. */

/* Creates the room element described by record spawnRec (type at +6: 1 character, 2 object, 3/4/7 zones, 4 exit, 5
 * light, 8 monitor, 10 timed object, 11 sound) and returns the actor, or 0. */
extern "C" Ent *World_SpawnFromRecord(Rec *spawnRec) {
    switch (spawnRec->type) {
        case 1: {
            Ent *e = Mem_New(0x220, 0, 4);
            if (e != 0) {
                e = CActorCharacter_Ctor(e, spawnRec->fe);
            }
            if (e != 0) {
                MoveDirect(e, Vec3(spawnRec->x << 12, spawnRec->y << 12, spawnRec->z << 12));
                e->SetRotY(DegToRad(Fx32(spawnRec->angle << 12)));
                World_PlaceOnGround(gWorld, e);
                if (spawnRec->fe <= 0x38) {
                    gState->sims[spawnRec->fe].place = gWorld->place;
                }
            }
            return e;
        }
        case 2: {
            Ent *e = Mem_New(0x214, 0, 4);
            if (e != 0) {
                e = CActorObject_CtorFromId(e, spawnRec->fe);
            }
            if (e != 0) {
                MoveDirect(e, Vec3(spawnRec->x << 12, spawnRec->y << 12, spawnRec->z << 12));
                e->SetRotY(DegToRad(Fx32(spawnRec->angle << 12)));
                if (e->kind != 0xc) {
                    World_PlaceOnGround(gWorld, e);
                }
                if (e->kind == 4) {
                    MoveY(e, Fx32(0x4cc));
                }
            }
            return e;
        }
        case 3: {
            Vec3 pos(spawnRec->x << 12, spawnRec->y << 12, spawnRec->z << 12);
            Vec3 size(spawnRec->b8[1] << 12, spawnRec->fa << 12, spawnRec->fb << 12);
            size /= 0x2000;
            Hit *h = World_AddZone(gWorld, pos, size, 0x13);
            if (h != 0) {
                ZoneTrigger_SetScript(h, spawnRec->b8[0], spawnRec->fc, spawnRec->fd);
            }
            break;
        }
        case 4: {
            Vec3 pos(spawnRec->x << 12, spawnRec->y << 12, spawnRec->z << 12);
            Vec3 size(spawnRec->ff << 12, spawnRec->f10 << 12, spawnRec->f11 << 12);
            size /= 0x2000;
            Hit *h = World_AddZone(gWorld, pos, size, 0x12);
            if (h != 0) {
                ZoneExit_SetDestination(h, spawnRec->fe, spawnRec->f12);
            }
            s32 id = spawnRec->f13;
            if (id != 0x1e) {
                Ent *e = Mem_New(0x218, 0, 4);
                if (e != 0) {
                    e = CActorMapExit_Ctor(e, id, h->f19);
                }
                Move(e, pos);
                e->SetRotY(DegToRad(Fx32(spawnRec->angle << 12)));
                CListManager_Remove(&gActorLists[gScreen], e);
                CListManager_AddHead(&gActorLists[gScreen], e);
                if (gWorld->place == 2) {
                    switch (id) {
                        case 1: {
                            Vec3 ofs(0x800, 0, 0x800);
                            MoveDirect(e, e->GetPos() + ofs);
                        }
                        /* fall through */
                        case 0xe:
                        case 0x14:
                        case 0x16:
                            e->flags &= ~4;
                            break;
                    }
                }
                ZoneExit_SetDoor(h, e);
                return e;
            }
            break;
        }
        case 5: {
            u32 n = spawnRec->size;
            Light_Create(&gRoomLights, Vec3(spawnRec->x << 12, spawnRec->y << 12, spawnRec->z << 12),
                         Vec3(spawnRec->fb << 12, spawnRec->fc << 12, spawnRec->fd << 12), Fx32(n << 12),
                         Fx32((n >> 1) << 12));
            break;
        }
        case 7: {
            Vec3 size(spawnRec->b8[1] << 12, spawnRec->fa << 12, spawnRec->fb << 12);
            size /= 0x2000;
            World_AddZone(gWorld, Vec3(spawnRec->x << 12, spawnRec->y << 12, spawnRec->z << 12), size, spawnRec->b8[0]);
            break;
        }
        case 8: {
            Ent *e = Mem_New(0x20, 0, 4);
            if (e != 0) {
                e = CActorScriptVarMonitor_Ctor(e, spawnRec->b8[1], spawnRec->fa, spawnRec->fb != 0);
            }
            if (e != 0) {
                CActorScriptVarMonitor_WaitForFlag(e, spawnRec->b8[0]);
            }
            return e;
        }
        case 10: {
            if ((gState->bits[spawnRec->fb >> 5] & (1 << (spawnRec->fb & 0x1f))) || spawnRec->fa != gState->GetClock()->day) {
                return 0;
            }
            s32 h = gState->GetClock()->hour;
            if (h >= 24) {
                h -= 24;
            }
            h -= spawnRec->b8[1] * 8;
            if (h < 0 || h >= 8) {
                return 0;
            }
            Ent *e = Mem_New(0x214, 0, 4);
            if (e != 0) {
                e = CActorObject_CtorFromId(e, spawnRec->b8[0] + 0x47);
            }
            if (e != 0) {
                e->f148 = spawnRec->fb;
                MoveDirect(e, Vec3(spawnRec->x << 12, spawnRec->y << 12, spawnRec->z << 12));
                World_PlaceOnGround(gWorld, e);
            }
            return e;
        }
        case 11: {
            s32 snd = data_0212fb88[spawnRec->b8[0]];
            Vec3 pos(spawnRec->x << 12, spawnRec->y << 12, spawnRec->z << 12);
            Sound_PlayAt(snd, &pos);
            break;
        }
    }
    return 0;
}
