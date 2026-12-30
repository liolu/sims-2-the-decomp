/* compiler: 1.2/sp2p3 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef long s32;
typedef unsigned long u32;
typedef struct Ent {
    u8 pad0[0x1c];
    s32 x;
    s32 y;
    s32 f24;
    s32 idx;
    s32 mx;
    s32 my;
} Ent;
typedef struct MapInfo {
    u16 *tiles;
    u8 w;
    u8 h;
    u8 pad[2];
} MapInfo;
extern Ent *gArcadeCopter;
extern MapInfo data_02126138[];
extern u8 *data_0213f928;

/* Returns 1 if the falling character overlaps a non-empty pixel of the passing cloud, which can then slow the
 * fall. */
s32 ArcadeCopter_IsInCloud(void) {
    Ent *e         = gArcadeCopter;
    s32 cloudIndex = e->idx;
    s32 shotPixelY;
    s32 my;
    s32 shotPixelX;
    u16 *tiles;
    s32 i;
    s32 w;
    s32 h;
    s32 cloudX;
    s32 lineOffset;
    s32 row;
    u8 *tilePixels;
    s32 dx;
    u16 tileId;
    if (cloudIndex < 0) {
        return 0;
    }
    shotPixelY = (e->y >> 12) + 2;
    shotPixelX = e->x >> 12;
    cloudX     = e->mx >> 12;
    row        = e->my >> 12;
    w          = data_02126138[cloudIndex].w;
    h          = data_02126138[cloudIndex].h;
    tiles      = data_02126138[cloudIndex].tiles;
    if ((shotPixelY < row) || (shotPixelY >= (row + (h * 8)))) {
        return 0;
    }
    if (((shotPixelX + 8) < cloudX) || (shotPixelX >= (cloudX + (w * 8)))) {
        return 0;
    }
    lineOffset = shotPixelY - row;
    row        = w * (lineOffset >> 3);
    lineOffset = (lineOffset & 7) << 3;
    tilePixels = data_0213f928;
    for (i = 0; i < 8; i++, shotPixelX++) {
        dx     = shotPixelX - cloudX;
        tileId = *((u16 *) (((u8 *) tiles) + ((row + (dx >> 3)) << 1)));
        if ((*((u8 *) ((((u32) tilePixels) + (tileId << 6)) + (lineOffset + (dx & 7))))) != 0) {
            return 1;
        }
    }

    return 0;
}
