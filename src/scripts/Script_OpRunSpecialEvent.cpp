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
    Fx32 operator+(const Fx32 &b) const {
        return Fx32(v + b.v);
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
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Queue {
    u8 pad0[8];
    s32 pos;
    s32 count;
    u8 items[1];

    u8 &At(u32 i) {
        return items[i];
    }
    void Clear() {
        pos   = 0;
        count = 0;
    }
    void Insert(u8 v) {
        s32 i;
        for (i = pos; i > count; i--) {
            At(i) = At(i - 1);
        }
        items[count] = v;
        count++;
        pos++;
    }
};

struct S1a4 {
    u32 unk0;
    u8 *res;
};

struct Ent {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padC[0x78 - 0xc];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    s32 mtx[16];
    u8 dirty;
    u8 padDD[0x130 - 0xdd];
    Queue *queue;
    u8 pad134[0x14c - 0x134];
    u8 f14c[0x1a4 - 0x14c];
    S1a4 s1a4;

    void SetRot(const Vec3 &r) {
        if (!(r == rot)) {
            rot   = r;
            dirty = 1;
        }
    }
    void SetRotY(Fx32 ry) {
        Vec3 r(rot.x, ry, rot.z);
        SetRot(r);
    }
};

struct Mgr {
    u8 pad[4];
};

struct Glob {
    u32 flags;
    u8 pad4[0x20 - 4];
    u32 bits[1];
    u8 pad24[0x41f8 - 0x24];
    Mgr mgr;
    u8 pad41fc[0x44d0 - 0x41fc];
    u8 month;
    u8 done;
};

struct World {
    u8 pad0[0xf8];
    Ent *player;
};

struct Date {
    s32 year, month, day, week;
};

struct Time {
    s32 hour, min, sec;
};

extern "C" {
extern World *gWorld;
extern Glob *gState;
extern Fx32 gAngle180Deg;
extern Fx32 gAngle90Deg;
void Screen_PushCurrent(s32);
void Screen_PopCurrent(void);
Ent *World_FindActor(World *, s32, s32);
void ModelAnim_LoadVisibility(void *);
void ModelAnim_SetNodeVisible(void *, u32, s32);
void RTC_GetDateTime(Date *, Time *);
Ent *Mem_New(s32, s32, s32);
u16 Hotel_GetObjectOfMonth(Mgr *, s32);
Ent *CActorObject_CtorFromId(Ent *, s32);
}

static inline u8 GetCount(S1a4 *s) {
    u8 *p = s->res;
    return *(p + *(s32 *) (p + *(u16 *) (p + 0xe) + 0xc) + 0x17);
}

/* Message handler: 0x11 refreshes the visible parts of an actor, 0x1e spawns the actor of the current month,
   0x15 spawns the actor that depends on the player's id. */

/* Script command 0x4B: special cases; 0x11 shows the found plates on object p1, 0x1E creates the console's object
 * of the month, 0x15 creates an object depending on the hero. */
extern "C" void Script_OpRunSpecialEvent(void *self, u8 *params) {
    switch (params[0]) {
        case 0x11: {
            Screen_PushCurrent(0);
            Ent *object = World_FindActor(gWorld, 0xb, params[1]);
            if (object != 0) {
                ModelAnim_LoadVisibility(object->f14c);
                u32 i;
                S1a4 *s = &object->s1a4;
                for (i = 0; i < GetCount(s); i++) {
                    ModelAnim_SetNodeVisible(object->f14c, i, 0);
                }
                for (s32 j = 0; j < 24; j++) {
                    ModelAnim_SetNodeVisible(object->f14c, j + 1, (gState->bits[j >> 5] & (1 << (j & 0x1f))) ? 1 : 0);
                }
            }
            Screen_PopCurrent();
            break;
        }
        case 0x1e: {
            Screen_PushCurrent(0);
            Date date;
            Time t;
            RTC_GetDateTime(&date, &t);
            if (date.month != gState->month) {
                gState->month = date.month;
                gState->done  = 0;
            }
            if (gState->done == 0) {
                Ent *object = Mem_New(0x214, 3, 4);
                if (object != 0) {
                    object =
                        CActorObject_CtorFromId(object, Hotel_GetObjectOfMonth(&gState->mgr, (u8) (date.month - 1)) - 0x3b);
                }
                Vec3 p(-0x1f000, 0x2000, 0x39000);
                if (p != object->pos) {
                    object->pos   = p;
                    object->dirty = 1;
                }
                if (object->id == 0xb2 || object->id == 0x66) {
                    object->SetRotY(gAngle180Deg);
                } else if (object->id == 0x7e) {
                    object->SetRotY(gAngle180Deg + gAngle90Deg);
                }
                object->queue->Clear();
                object->queue->Insert(0x5e);
            }
            Screen_PopCurrent();
            break;
        }
        case 0x15: {
            Screen_PushCurrent(0);
            s32 id           = 0x128;
            s32 clearFlagBit = 0;
            u16 cur          = gWorld->player->id;
            if (cur == 0x3b) {
                clearFlagBit = 1;
            } else if (cur == 0x3a) {
                id = 5;
            } else if (cur == 0x3c) {
                id           = 5;
                clearFlagBit = 1;
            }
            Ent *object = Mem_New(0x214, 3, 4);
            if (object != 0) {
                object = CActorObject_CtorFromId(object, id);
            }
            Vec3 p(0x7800, 0, 0x91000);
            if (p != object->pos) {
                object->pos   = p;
                object->dirty = 1;
            }
            object->SetRotY(gAngle180Deg);
            if (clearFlagBit) {
                object->flags &= ~0x10000000;
            }
            Screen_PopCurrent();
            break;
        }
    }
}
