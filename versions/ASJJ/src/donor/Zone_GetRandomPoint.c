/* compiler: 1.2/sp2p3  */
/* World_GetZoneCount from sims-2-the/src/auto/World_GetZoneCount.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef long s32;
typedef long long s64;
extern s64 Random_GetRange(s32, s32);
extern double _dflt(s64);

/* Writes to outPos a random point of zone zone in x and z; the height stays that of the center. */
void Zone_GetRandomPoint(s32 *zone, s32 *outPos) {
    volatile s32 loc[7];
    s32 halfSize;
    s32 offset;
    s32 v0;
    s32 v1;
    s32 v2;

    v0        = zone[0];
    loc[4]    = v0;
    outPos[0] = v0;
    v1        = zone[1];
    loc[5]    = v1;
    outPos[1] = v1;
    v2        = zone[2];
    loc[6]    = v2;
    outPos[2] = v2;
    halfSize  = zone[3] >> 12;
    offset    = (s32) (4096.0 * (0.01 * _dflt(Random_GetRange((-halfSize) * 100, halfSize * 100))));
    loc[0]    = offset;
    loc[2]    = offset;
    outPos[0] += offset;
    halfSize = zone[5] >> 12;
    offset   = (s32) (4096.0 * (0.01 * _dflt(Random_GetRange((-halfSize) * 100, halfSize * 100))));
    loc[1]   = offset;
    loc[3]   = offset;
    outPos[2] += offset;
}
