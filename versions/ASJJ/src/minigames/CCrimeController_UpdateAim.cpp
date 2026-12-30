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
    Fx32 &operator+=(const Fx32 &b) {
        v += b.v;
        return *this;
    }
    Fx32 operator+(const Fx32 &b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool Less(s32 b) const {
        return v < b;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3((x - b.x).v, (y - b.y).v, (z - b.z).v);
    }
};

struct Icon {
    void *obj;
    u16 active : 1;
    u16 kind : 4;
};

struct Ent {
    u8 pad0[0xa];
    u16 id;
    u16 type;
    u8 padE[0x78 - 0xe];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    s32 mtx[16];
    u8 dirty;
    u8 padDD[0x128 - 0xdd];
    u8 props[0x214 - 0x128];
    Icon icon;

    const Vec3 &GetPos() const {
        return pos;
    }
    void SetRot(const Vec3 &r) {
        if (!(r == rot)) {
            rot   = r;
            dirty = 1;
        }
    }
    void SetRotY(Fx32 ry) {
        SetRot(Vec3(rot.x, ry, rot.z));
    }
};

struct Node {
    Ent *ent;
    Node *next;
};

struct List {
    u8 p[0x34];
};

struct Room {
    s16 f0;
    s16 angle;
};

struct Target {
    Ent *ent;
    u16 time;
};

struct Self {
    u8 pad0[4];
    Ent *player;
    u8 pad8[0x28 - 8];
    Room *room;
    u8 pad2c[4];
    Fx32 baseAngle;
    Target targets[4];
};

extern "C" {
extern s32 gScreen;
extern List gActorLists[];
extern u8 *gState;
extern Fx32 gAngleZero;
extern Fx32 gAngle360Deg;
extern Fx32 gAngle180Deg;
extern Fx32 gAngle5Deg;
Node *CListManager_GetHead(List *);
Fx32 Vec3_LengthSq(const Vec3 &);
void CControllerManager_SendMessage(void *, s32, void *, s32);
s32 FX_Atan2(s32, s32);
void Bubble_Show(Icon *, Ent *, s32, s32, u16);
}

static inline Fx32 Same(const Fx32 &a) {
    return a;
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(FX_Atan2(y.v, x.v));
}

static inline Fx32 GetAngle(const Vec3 &d) {
    Fx32 a = Atan2(d.x, d.z);
    a += gAngle180Deg;
    return a;
}

static inline Fx32 Wrap(Fx32 a) {
    while (a.v < gAngleZero.v) {
        a.v += gAngle360Deg.v;
    }
    while (a.v > gAngle360Deg.v) {
        a.v -= gAngle360Deg.v;
    }
    return a;
}

/* Turns the player according to the stylus slide and locks up to 4 scared goons in line, within 50 units, with an
 * icon and a 60-frame delay. */
extern "C" void CCrimeController_UpdateAim(Self *self) {
    u8 i;
    Fx32 angleOffset = Same(Fx32(-self->room->angle << 12) * Fx32(0x47));
    self->player->SetRotY(self->baseAngle + angleOffset);
    for (Node *n = CListManager_GetHead(&gActorLists[gScreen]); n != NULL; n = n->next) {
        Ent *goon = n->ent;
        if (goon->type == 2 && *(s32 *) (gState + goon->id * 0x2c + 0x21f4) == 9) {
            if (Vec3_LengthSq(goon->GetPos() - self->player->GetPos()) < Fx32(0x9c4000)) {
                u8 done = 0;
                CControllerManager_SendMessage(goon->props, 0x49, &done, 2);
                if (done == 0) {
                    u8 scared = 0;
                    CControllerManager_SendMessage(goon->props, 0x47, &scared, 2);
                    if (scared != 0) {
                        u8 knockedOut = 1;
                        CControllerManager_SendMessage(goon->props, 0x48, &knockedOut, 2);
                        if (knockedOut == 0) {
                            Vec3 d2          = self->player->GetPos() - goon->GetPos();
                            Fx32 goonAngle   = GetAngle(d2);
                            Fx32 playerAngle = self->player->rot.y;
                            goonAngle        = Wrap(goonAngle);
                            playerAngle      = Wrap(playerAngle);
                            if ((playerAngle - goonAngle).Less(gAngle5Deg.v) &&
                                playerAngle - goonAngle > Fx32(-gAngle5Deg.v)) {
                                for (i = 0; i < 4; i++) {
                                    if (self->targets[i].ent == NULL && goon->icon.active != 1) {
                                        self->targets[i].time = 0x3c;
                                        Bubble_Show(&goon->icon, goon, 4, 3, self->targets[i].time);
                                        self->targets[i].ent = goon;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
