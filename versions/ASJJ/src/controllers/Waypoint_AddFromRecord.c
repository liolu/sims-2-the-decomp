/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *gWorld;
extern void *Mem_New(s32, s32, s32);
extern void Mem_Copy(void *, void *, s32);
extern void Mem_Set(void *, s32, s32);

static inline void cz(void *d, void *src, s32 n) {
    if (src != NULL) {
        Mem_Copy(d, src, n);
    } else {
        Mem_Set(d, 0, n);
    }
}

/* Adds to the room graph (World+0x6C) a pointId described by record: s16 position x, y, z, radius at +8, ids of
 * the 4 neighbours at +0xA. pointId is the pointId id. */
s32 Waypoint_AddFromRecord(u8 *record, s32 unused, s32 pointId) {
    u16 links[4];
    volatile s32 vs[8];
    s32 radius;
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 *r4;
    u8 *graph;
    s32 *q;
    s32 t;
    s32 t0;
    u8 pointCount;
    s32 newIndex;

    posX     = ((s32) * (s16 *) (record + 0)) << 12;
    vs[5]    = posX;
    posY     = ((s32) * (s16 *) (record + 2)) << 12;
    vs[6]    = posY;
    r4       = (u8 *) (s32) * (s16 *) (record + 4);
    posZ     = ((s32) r4) << 12;
    vs[7]    = posZ;
    graph    = ((u8 *) gWorld) + 0x6C;
    links[0] = record[0xA];
    links[1] = record[0xC];
    links[2] = record[0xE];
    links[3] = record[0x10];
    radius   = ((u32) record[8]) << 12;
    vs[0]    = radius;
    r4       = Mem_New(0x4C, 3, 4);
    if (r4 != NULL) {
        t0                  = vs[0];
        t                   = vs[5];
        vs[1]               = t0;
        vs[2]               = t;
        *(s32 *) (r4 + 0)   = t;
        t                   = vs[6];
        vs[3]               = t;
        *(s32 *) (r4 + 4)   = t;
        t                   = vs[7];
        vs[4]               = t;
        *(s32 *) (r4 + 8)   = t;
        *(s32 *) (r4 + 0xC) = vs[1];
        q                   = (s32 *) (r4 + 0x28);
        do {
            q++;
        } while (q != (s32 *) (r4 + 0x40));
        *(u16 *) (r4 + 0x40) = pointId;
        cz(r4 + 0x42, links, 8);
        Mem_Set(r4 + 0x10, 0, 0x18);
    }
    pointCount                                       = graph[0x80];
    graph[0x80]                                      = pointCount + 1;
    *(void **) (graph + pointCount * 4)              = r4;
    newIndex                                         = (s32) graph[0x80] - 1;
    *(u8 *) (*(u8 **) (graph + newIndex * 4) + 0x4A) = newIndex;
    return 0;
}
