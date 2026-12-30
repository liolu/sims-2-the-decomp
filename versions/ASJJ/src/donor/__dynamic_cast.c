/* compiler: 1.2/sp2p3  */
/* func_02112244 from sims-2-the/src/auto/func_02112244.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;
extern void DynamicCast_SearchBases(void *, s32, void *);
typedef struct {
    s32 p0;
    s32 p1;
    s32 p2;
    s32 n0;
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad0;
    s32 n1;
    u8 c0;
    u8 c1;
    u8 pad1[2];
    s32 n2;
    u8 d0;
    u8 d1;
} Blk2244;

/* Converts a C++ pointer to another class after checking the real type of the object; returns 0 if the conversion
 * is impossible. */
s32 __dynamic_cast(u8 *object, s32 arg1, s32 arg2) {
    Blk2244 blk;
    u8 *base;

    base = *(u8 **) object - 8;
    if (*(s32 *) (base + 4) == 0) {
        return 0;
    }
    blk.p0 = (s32) object;
    blk.p1 = arg1;
    blk.p2 = arg2;
    blk.n0 = 0;
    blk.b0 = 0;
    blk.b1 = 0;
    blk.b2 = 0;
    blk.n1 = 0;
    blk.c0 = 0;
    blk.c1 = 0;
    blk.n2 = 0;
    blk.d0 = 0;
    blk.d1 = 1;
    DynamicCast_SearchBases(object + *(s32 *) base, *(s32 *) (base + 4), &blk);
    if (blk.n1 != 0 && blk.c0 != 0 && blk.c1 == 0) {
        return blk.n1;
    }
    if (blk.n0 != 0 && blk.b0 != 0 && blk.b2 != 0 && blk.b1 == 0) {
        return blk.n0;
    }
    return 0;
}
