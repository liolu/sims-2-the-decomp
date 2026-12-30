/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gTextContexts;
extern u8 gScreen;

/* Copies tileCount drawn text tiles from pixels to VRAM at tile firstTile and writes their numbers into the map at
 * mapCell. */
void Text_CopyTilesToVram(u32 *pixels, s32 tileCount, u8 *mapCell, u8 *vramBase, s32 firstTile) {
    s32 tileNo;
    s32 total;
    u32 size;
    s32 wordCount;
    s32 w;
    s32 idx;
    u8 *entry;
    u32 *dst;

    tileNo = firstTile;
    total  = tileCount;
    tileCount -= 1;
    if (total != 0) {
        do {
            idx       = *(s32 *) &gScreen;
            entry     = &gTextContexts + idx * 0x44;
            size      = *(u32 *) (entry + 0x2C);
            dst       = (u32 *) (vramBase + tileNo * size);
            wordCount = size >> 2;
            w         = wordCount - 1;
            if (wordCount != 0) {
                do {
                    *dst++ = *pixels++;
                } while (w-- != 0);
            }
            idx   = *(s32 *) &gScreen;
            entry = &gTextContexts + idx * 0x44;
            if (*(s32 *) (entry + 0x30) == 1) {
                *(u16 *) mapCell = tileNo;
            } else if (*(s32 *) (entry + 0x14) == -1) {
                *(u16 *) mapCell = tileNo | (*(u16 *) mapCell & 0xF000);
            } else {
                *(u16 *) mapCell = tileNo | *(s32 *) (entry + 0x18);
            }
            mapCell += 0x40;
            tileNo++;
        } while (tileCount-- != 0);
    }
}
