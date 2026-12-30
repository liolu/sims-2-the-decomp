/* compiler: 1.2/sp2p3 */
#include "game.h"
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

struct Ev {
    u8 pad[0x13];
    u8 done;
    u8 pad2[0x28 - 0x14];
    s32 id;
    Vec3 pos;
    u8 c[4];
    u8 mode;
};

struct Slot {
    u8 c[21][4];
    s32 n;
};

extern "C" {
void *Mem_New(s32, s32, s32);
Thing *CActorObject_CtorFromId(void *, s32);
u16 RoomGrid_GetFileId(s32 a);
s32 RomBin_Load(s32 a);
void RoomGrid_PlaceActor(Thing *a, s32 b, s32 c, s32 d, s32 e);
extern GameState *gState;

/* Creates object +0x28 at the given position; if +0x3C is set, adds it to the current room grid instead (14
 * furniture at most). */
void CCreateController_Update(Ev *self) {
    Thing *object;
    object = (Thing *) Mem_New(0x214, 3, 4);
    if (object != 0) {
        object = CActorObject_CtorFromId(object, self->id);
    }
    if (self->mode == 0) {
        if (self->pos != object->pos) {
            object->pos   = self->pos;
            object->dirty = 1;
        }
    } else {
        s32 id = gState->unk_44E0;
        if (id != -1) {
            u8 *hotelData = gState->hotel;
            Slot *s       = (Slot *) (hotelData + *(s32 *) (hotelData + 0x2e0) * 0x58);
            if (s->n < 14) {
                s32 r      = RomBin_Load(RoomGrid_GetFileId(id));
                s32 k      = s->n++;
                s->c[k][0] = self->c[0];
                s->c[k][1] = self->c[1];
                s->c[k][2] = self->c[2];
                s->c[k][3] = self->c[3];
                RoomGrid_PlaceActor(object, self->c[1], self->c[2], self->c[3], r);
            }
        }
    }
    self->done = 1;
}
}
