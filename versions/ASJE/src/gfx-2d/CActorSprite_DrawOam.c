/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Oam {
    u32 y : 8;
    u32 rs : 2;
    u32 mode : 2;
    u32 mosaic : 1;
    u32 dbl : 1;
    u32 shape : 2;
    u32 x : 9;
    u32 aff : 3;
    u32 hf : 1;
    u32 vf : 1;
    u32 size : 2;
    u32 tile : 10;
    u32 prio : 2;
    u32 pal : 4;
    u32 pad : 16;
} Oam;

typedef struct Res {
    u16 data;
    u16 hdr;
} Res;

typedef struct Obj {
    u8 pad0[0x10];
    Oam oam;
    u8 pad18[3];
    u8 idx;
    u16 cnt;
    u8 pad1e[2];
    Res *res;
    u8 pad24[0xc];
    s32 f30;
    s32 f34;
    u8 pad38[0xe];
    u16 tile;
    u8 f48;
    u8 mode;
    u8 pad4a[0xe];
    s32 px;
    s32 py;
    u8 pad60[0x12];
    u8 n0;
    u8 n1;
} Obj;

typedef struct OamMgr {
    u8 *cur;
    u8 *disp;
    u8 bufA[0x800];
    u8 bufB[0x800];
    u8 pad[0x321];
    u8 n;
    u8 pad2[2];
} OamMgr;

typedef struct WH {
    u8 w;
    u8 h;
} WH;

typedef struct Raw4 {
    u8 b[4];
} Raw4;

typedef union Cell {
    Raw4 raw;
    struct {
        s32 x : 9;
        s32 y : 9;
        u32 size : 2;
        u32 shape : 2;
        u32 tile : 10;
    } f;
} Cell;

typedef struct SPos {
    s16 x;
    s16 y;
} SPos;

typedef struct Pos {
    s32 x;
    s32 y;
} Pos;

typedef struct Loc {
    Oam oam;
    SPos p;
    Pos pos;
    Oam attr;
    Cell cell;
} Loc;

u8 *RomBin_Get(u16);
s32 Fx_GetRaw(s32 *);
void Oam_CopyAttributes(Oam *, Oam *);
void Oam_GetSpriteSize(s32, s32, WH *);
s32 Fx_GetShift(void);
s32 Oam_WriteEntry(s32, Oam *);
void Oam_HideEntry(s32);

extern s32 gScreen;
extern u8 data_0213c0f9[];
extern u32 data_021392bc;
extern OamMgr gOam[];

/* Writes the cells of the sprite to OAM with position, offset, palette, priority and optional scaling. */
s32 CActorSprite_DrawOam(Obj *self) {
    Loc scratch;
    WH wh;
    u16 tile;
    Raw4 *cellData;
    s32 t;
    s32 cellCount;
    u8 *d8;
    s32 flag;
    u8 *bank;
    u8 *base;
    u16 off;
    s32 s0;
    s32 s1;
    s32 d;
    s32 v;

    if (self->tile == 0xFFFF) {
        return 0;
    }
    scratch.oam   = self->oam;
    scratch.pos.x = self->px;
    scratch.pos.y = self->py;
    flag          = self->mode & 2;
    if (self->f48 == 0) {
        scratch.p.x   = scratch.pos.x >> 12;
        scratch.p.y   = scratch.pos.y >> 12;
        scratch.oam.x = scratch.p.x;
        self->oam.x   = scratch.oam.x;
        scratch.oam.y = scratch.p.y;
        self->oam.y   = scratch.oam.y;
        if (self->mode & 0x20) {
            flag |= 1;
        }
        bank      = RomBin_Get(self->res->hdr);
        base      = bank + 0xc;
        off       = ((u16 *) (bank + 0xc))[self->idx];
        cellData  = (Raw4 *) (base + off + 0xa + bank[0xb] * 6 + bank[0xa] * 2);
        tile      = self->tile;
        s0        = Fx_GetRaw(&self->f30);
        s1        = Fx_GetRaw(&self->f34);
        cellCount = base[off] & 0x1f;
        self->n0  = *(u8 *) ((u32) data_0213c0f9 + gScreen * 0x132c);
        if (cellCount != 0) {
            d8 = scratch.cell.raw.b;
            for (; cellCount != 0; cellCount--) {
                d8[0] = cellData->b[0];
                d8[1] = cellData->b[1];
                d8[2] = cellData->b[2];
                d8[3] = cellData->b[3];
                Oam_CopyAttributes(&scratch.attr, &scratch.oam);
                scratch.attr.tile  = tile + (scratch.cell.f.tile << self->oam.dbl);
                scratch.attr.size  = scratch.cell.f.size;
                scratch.attr.shape = scratch.cell.f.shape;
                Oam_GetSpriteSize(scratch.attr.shape, scratch.attr.size, &wh);
                if (scratch.attr.rs == 0) {
                    if (scratch.attr.hf == 1) {
                        d = -(scratch.cell.f.x + wh.w);
                    } else {
                        d = scratch.cell.f.x;
                    }
                } else {
                    t = s0 * (scratch.cell.f.x + ((u32) wh.w >> 1));
                    if (t >= 0) {
                        d = (t + data_021392bc) >> Fx_GetShift();
                    } else {
                        d = -(-t + data_021392bc) >> Fx_GetShift();
                    }
                    if (scratch.attr.rs == 3) {
                        d -= wh.w;
                    } else {
                        d -= (u32) wh.w >> 1;
                    }
                }
                scratch.attr.x = scratch.p.x + d;
                if (scratch.attr.rs == 0) {
                    if (scratch.attr.vf == 1) {
                        d = -(scratch.cell.f.y + wh.h);
                    } else if ((u8) flag & 2) {
                        d                 = -(scratch.cell.f.y + wh.h);
                        scratch.attr.vf   = 1;
                        scratch.attr.prio = 0;
                    } else {
                        d = scratch.cell.f.y;
                    }
                } else {
                    t = s1 * (scratch.cell.f.y + ((u32) wh.h >> 1));
                    if (t >= 0) {
                        d = (t + data_021392bc) >> 16;
                    } else {
                        d = -((-t + data_021392bc) >> 16);
                    }
                    if (scratch.attr.rs == 3) {
                        d -= wh.h;
                    } else {
                        d -= (u32) wh.h >> 1;
                    }
                }
                v = scratch.p.y + d;
                cellData++;
                if (v + 0x40 >= 0 && v + 0x40 <= 0x100) {
                    scratch.attr.y = v;
                    Oam_WriteEntry(gOam[gScreen].n, &scratch.attr);
                    if ((u8) flag & 3) {
                        Oam_HideEntry(gOam[gScreen].n - 1);
                    }
                }
            }
        }
        self->n1 = *(u8 *) ((u32) data_0213c0f9 + gScreen * 0x132c);
    } else {
        self->oam.x    = scratch.pos.x >> 12;
        self->oam.y    = scratch.pos.y >> 12;
        self->oam.tile = self->tile;
        cellCount      = self->cnt;
        for (; cellCount > 0; cellCount--) {
            if (self->mode & 0x20) {
                Oam_HideEntry(gOam[gScreen].n);
            }
            Oam_WriteEntry(gOam[gScreen].n, &self->oam);
            self->oam.x += 0x20;
            self->oam.tile += self->oam.size << 2;
        }
    }
    return 1;
}
