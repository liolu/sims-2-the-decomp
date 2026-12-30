/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Res {
    u16 data;
    u16 hdr;
} Res;

typedef struct Cell {
    u8 pad0[4];
    u16 off;
} Cell;

typedef struct Obj {
    u8 pad0[4];
    u32 flags;
    u8 pad8[8];
    u32 lo : 13;
    u32 dbl : 1;
    u32 hi : 18;
    u32 tid : 10;
    u32 rest : 22;
    u8 pad18[2];
    u8 prev;
    u8 idx;
    u8 pad1c[4];
    Res *res;
    u8 pad24[0x20];
    u16 size;
    u16 tile;
    u8 pad48;
    u8 mode;
    u8 slot;
} Obj;

typedef struct Entry {
    s32 key;
    Res *res;
    u16 tiles[16];
    u8 cnt[15];
    u8 last;
} Entry;

extern Entry *data_021392c0[];
extern s32 gScreen;
extern void *gGame;

s32 CActorSprite_GetFrameVramSize(Obj *o);
s32 Game_GetFrameCount(void *);
void Oam_FreeTilesDeferred(u16, u16, u8);
s32 Oam_AllocTiles(Res *, u16, u32);
u8 *RomBin_Get(u16);
void CActorSprite_UnpackTiles(Obj *, u8 *);

/* Reserves or shares the video memory of the sprite through the tile cache (0x38 bytes per slot, +0x4A), then
 * loads the wanted frame into it. */
u8 CActorSprite_UpdateTiles(Obj *self, s32 allowLoad) {
    u32 mode;
    u32 flags;
    u16 tile;
    s32 needLoad;
    s32 mustUnpack;
    u16 byteCount;
    u32 idx;
    u8 *bank;
    Cell *cell;

    mode       = self->mode;
    flags      = self->flags;
    mustUnpack = 1;
    needLoad   = 0;
    if (allowLoad == 1 && (flags & 0x40000000) && !(flags & 2) && ((flags & 0x80) || self->tile == 0xFFFF)) {
        needLoad = 1;
    }
    if (needLoad) {
        byteCount = CActorSprite_GetFrameVramSize(self);
        if (mode & 3) {
            if (mode & 1) {
                if ((data_021392c0[gScreen][self->slot].res != self->res || data_021392c0[gScreen][self->slot].cnt[0] == 0 ||
                     self->idx != data_021392c0[gScreen][self->slot].last) &&
                    data_021392c0[gScreen][self->slot].key != Game_GetFrameCount(gGame)) {
                    if (self->tile == 0xFFFF) {
                        data_021392c0[gScreen][self->slot].cnt[0]++;
                    } else {
                        Oam_FreeTilesDeferred(self->tile, self->size, self->dbl);
                        self->tile = 0xFFFF;
                    }
                    data_021392c0[gScreen][self->slot].res      = self->res;
                    tile                                        = Oam_AllocTiles(0, byteCount, 0);
                    data_021392c0[gScreen][self->slot].last     = self->idx;
                    data_021392c0[gScreen][self->slot].tiles[0] = tile;
                    data_021392c0[gScreen][self->slot].key      = Game_GetFrameCount(gGame);
                } else {
                    if (self->tile == 0xFFFF) {
                        data_021392c0[gScreen][self->slot].cnt[0]++;
                    }
                    mustUnpack = 0;
                    tile       = data_021392c0[gScreen][self->slot].tiles[0];
                }
            } else {
                idx = self->idx;
                if (data_021392c0[gScreen][self->slot].cnt[idx] != 0) {
                    tile       = data_021392c0[gScreen][self->slot].tiles[idx];
                    mustUnpack = 0;
                } else {
                    tile                                          = Oam_AllocTiles(0, byteCount, 0);
                    data_021392c0[gScreen][self->slot].tiles[idx] = tile;
                }
                data_021392c0[gScreen][self->slot].cnt[idx]++;
                if (idx != self->prev && self->tile != 0xFFFF) {
                    data_021392c0[gScreen][self->slot].cnt[self->prev]--;
                    if (data_021392c0[gScreen][self->slot].cnt[self->prev] == 0) {
                        Oam_FreeTilesDeferred(self->tile, self->size, self->dbl);
                        self->tile                                           = 0xFFFF;
                        data_021392c0[gScreen][self->slot].tiles[self->prev] = 0xFFFF;
                    }
                }
            }
        } else {
            if (self->tile != 0xFFFF) {
                Oam_FreeTilesDeferred(self->tile, self->size, self->dbl);
            }
            tile = Oam_AllocTiles(0, byteCount, self->dbl);
        }
        if (tile == 0xFFFF) {
            tile       = 0xFFFF;
            mustUnpack = 0;
            byteCount  = mustUnpack;
        }
        self->tile = tile;
        self->tid  = tile;
        self->size = byteCount;
        if (mustUnpack == 1) {
            bank = RomBin_Get(self->res->hdr);
            cell = (Cell *) (bank + 0xc + ((u16 *) (bank + 0xc))[self->idx]);
            CActorSprite_UnpackTiles(self, RomBin_Get(self->res->data) + cell->off);
        }
        self->flags &= ~0x80;
    }
    self->prev = self->idx;
    return mustUnpack;
}
