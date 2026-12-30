/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;
typedef struct {
    s32 f0;
    u16 f4;
    u16 f6;
} Ent;

extern s32 gScreen;
extern Ent data_0213e570[];

extern U16Pair Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);

/* Chooses for the current screen the background bgLayer, first tile firstTile and palette a3 of window frames, and
 * loads file fileId (0xFFFF = none). */
void Menu_SetWindowTiles(s32 bgLayer, s32 fileId, u16 firstTile, s32 a3) {
    U16Pair sp14;
    U8Quad sp18;
    u8 *pb;
    u16 *ph;

    data_0213e570[gScreen].f0 = bgLayer;
    data_0213e570[gScreen].f4 = firstTile;
    data_0213e570[gScreen].f6 = a3;
    if (fileId == 0xffff) {
        return;
    }
    pb    = (u8 *) &sp18;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &sp14;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(data_0213e570[gScreen].f0, fileId, data_0213e570[gScreen].f4, a3 << 4, a3 << 4, 0, sp14, sp18, 2);
}
