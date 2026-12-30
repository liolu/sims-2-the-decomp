/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 data;
    u16 hdr;
} Res;

typedef struct {
    u8 pad0[2];
    u8 w;
    u8 h;
    u16 off;
} Cell;

typedef struct {
    u8 pad0[6];
    u16 n;
    u8 pad8[4];
    u16 tbl[1];
} Hdr;

u32 Oam_FindFreeTiles(u8 *map, s32 n, u32 start);
u8 *RomBin_Get(u16 id);
void File_Decompress(u8 *src, u32 dst);
extern u8 gOamTileUse[];
extern s32 gScreen;

static inline void LoadCells(Res *res, u32 start) {
    s32 off;
    u32 k;
    u32 dst;
    Hdr *hdr;
    Cell *c;

    hdr = (Hdr *) RomBin_Get(res->hdr);
    off = 0;
    for (k = 0; k < hdr->n; k++) {
        c   = (Cell *) ((u8 *) hdr + 0xc + hdr->tbl[k]);
        dst = off + ((gScreen << 21) + 0x6400000 + (start << 5));
        off += (c->w * c->h) / 2;
        File_Decompress(RomBin_Get(res->data) + c->off, dst);
    }
}

/* Reserves byteCount bytes of sprite tiles on the current screen and loads the frames of resource there if given;
 * returns the tile or 0xFFFF. */
u32 Oam_AllocTiles(Res *resource, u32 byteCount, s32 mode) {
    u32 tile;
    u32 tileCount;
    u32 start;
    u32 cur;
    u32 idx;
    u32 end;
    s32 bit;
    s32 mask;
    s32 bank;

    if (mode == 0) {
        tileCount = byteCount >> 6;
    } else {
        tileCount = byteCount >> 5;
    }
    tile = Oam_FindFreeTiles(gOamTileUse + (gScreen << 7), tileCount, 0);
    if (tile == 0xFFFF) {
        return 0xFFFF;
    }
    start = (u16) tile;
    end   = start + (u16) tileCount;
    cur   = start;
    if (cur < end) {
        bank = gScreen;
        do {
            idx = cur >> 3;
            bit = cur & 7;
            if (bit == 0 && end - cur >= 8) {
                mask = 0xFF;
                cur += 8;
            } else {
                mask = 1 << bit;
                cur += 1;
            }
            (gOamTileUse + (bank << 7))[idx] |= mask;
        } while (cur < end);
    }
    if (resource != NULL) {
        if (mode == 0) {
            LoadCells(resource, start);
        } else {
            LoadCells(resource, start);
        }
    }
    return tile;
}
