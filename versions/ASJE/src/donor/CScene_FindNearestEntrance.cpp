/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
/* func_0208475c from sims-2-the/src/auto/func_0208475c.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef long s32;
struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};
struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};
struct Mesh {
    u8 pad[0x12];
    u16 count;
};
struct Obj {
    u8 pad[0x3c];
    Mesh *mesh;
};
extern "C" {
extern s16 **RoomScripts_FindEntrance(Mesh *, u16);
extern Fx32 Vec3_LengthSq(const Vec3 &);

/* Returns the number of the room entrance nearest to position pos. */
u16 CScene_FindNearestEntrance(Obj *self, const Vec3 *pos) {
    Fx32 best     = Fx32(0x7FFFFFFF);
    s32 bestIndex = -1;
    s32 i;

    for (i = 0; i < self->mesh->count; i++) {
        s16 *entrance = *RoomScripts_FindEntrance(self->mesh, (u16) i);
        Fx32 distSq   = Vec3_LengthSq(*pos - Vec3(Fx32(entrance[0] << 12), Fx32(entrance[1] << 12), Fx32(entrance[2] << 12)));
        if (distSq < best) {
            best      = distSq;
            bestIndex = i;
        }
    }
    return bestIndex;
}
}
