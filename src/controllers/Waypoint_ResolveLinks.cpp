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
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
};

struct Node {
    Vec3 pos;
    u8 pad0c[4];
    Node *nb[4];
    u8 pad20[8];
    Fx32 dist[4];
    u8 pad38[8];
    u16 id;
    u16 link[4];
};

struct Graph {
    Node *n[32];
    u8 count;
};

extern "C" {
Fx32 Vec3_LengthSq(const Vec3 &);

/* After a room is loaded, connects each point to its neighbours: converts the 4 ids (+0x42) into pointers (+0x10)
 * and computes the squared distance (+0x28). */
void Waypoint_ResolveLinks(Graph *graph) {
    for (int i = 0; i < graph->count; i++) {
        for (int j = 0; j < 4; j++) {
            u16 id             = graph->n[i]->link[j];
            graph->n[i]->nb[j] = 0;
            if (id != 0) {
                for (int k = 0; k < graph->count; k++) {
                    if (id == graph->n[k]->id) {
                        graph->n[i]->nb[j]   = graph->n[k];
                        graph->n[i]->dist[j] = Vec3_LengthSq(graph->n[i]->pos - graph->n[i]->nb[j]->pos);
                        break;
                    }
                }
            }
        }
    }
}
}
