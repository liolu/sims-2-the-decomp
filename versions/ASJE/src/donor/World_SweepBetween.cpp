/* compiler: 1.2/sp2p3  */
/* func_020872e4 from sims-2-the/src/auto/func_020872e4.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
};
struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};
struct Box {
    Fx32 v[6];
};
struct Tri;
struct Hit {
    Tri *tri;
    s32 f4;
    Fx32 dist;
};
struct Col {
    u8 pad[0x38];
    void *mesh;
};
struct Obj {
    u8 pad[0xfc];
    Col *col;
};
extern "C" {
extern void Box_FromCenter(Box *out, const Vec3 *c, const Vec3 *h);
extern void Collision_SweepBox(void *a, Box *b, const Vec3 *dir, Hit *hit);

/* Moves a 4 x 2 x 4 unit box from point start to point end against the scenery and returns the free distance
 * (0x2000 = no obstacle). */
Fx32 World_SweepBetween(Obj *world, const Vec3 *start, const Vec3 *end) {
    if (world->col != 0 && world->col->mesh != 0) {
        Vec3 d(end->x - start->x, end->y - start->y, end->z - start->z);
        Box box;
        Vec3 center;
        Hit hit;
        center = *start;
        center.y += Fx32(0x3000);
        Vec3 half(Fx32(0x2000), Fx32(0x1000), Fx32(0x2000));
        Box_FromCenter(&box, &center, &half);
        Collision_SweepBox(world->col->mesh, &box, &d, &hit);
        return hit.dist;
    }
    return Fx32(0);
}
}
