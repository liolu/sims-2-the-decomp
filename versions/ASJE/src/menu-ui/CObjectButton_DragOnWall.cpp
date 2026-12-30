/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "m2c.h"

struct V2 {
    s32 x, y;
};

struct Door {
    s32 pos;
    u8 flags;
    u8 floor;
    u8 lo;
    u8 hi;
};

struct Map {
    s32 off;
    s32 x;
    s32 z;
    u16 w;
    u16 h;
    u8 pad10[4];
    u8 n;
    u8 n2;
    u8 pad16[6];
    s32 floors[1];

    u8 *Tiles() {
        return (u8 *) (n * 4) + (s32) &floors[0];
    }
    Door *GetDoor(s32 i) {
        s32 at;
        s32 k;
        at = n;
        k  = off;
        at = (s32) &floors[at];
        k += at;
        return (Door *) k + i;
    }
    Door *GetDoor(s32 *tab, s32 i) {
        s32 at;
        s32 k;
        at = n;
        k  = off;
        at = (s32) &tab[at];
        k += at;
        return (Door *) k + i;
    }
    u8 *Spots(s32 *tab) {
        return (u8 *) (n2 * 8) + (s32) ((u8 *) off + (s32) ((u8 *) (n * 4) + (s32) tab));
    }
    u8 *Spots() {
        return (u8 *) (n2 * 8) + (s32) ((u8 *) off + (s32) Tiles());
    }
};

struct Room {
    u8 pad0[0x28];
    u16 pal[16];
    V2 posA;
    V2 posB;
    u8 useB;
    u8 pad59[0x140 - 0x59];
    Map *map;
};

struct Def {
    u8 pad0[0x20];
    s32 w;
    s32 h;
};

struct Thing {
    u8 pad0[4];
    u32 flags;
};

struct Item {
    u8 pad0[0x80];
    s32 px;
    s32 py;
    u8 pad88[8];
    u8 sub90[0x14];
    u32 attr;
    u8 pada8[0x108 - 0xa8];
    s32 hw;
    s32 hh;
    u8 pad110[0x18];
    Room *room;
    Thing *thing;
    Def *def;
    u8 pad134[0x10];
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 oldX;
    s32 oldY;
    s32 spot;
    s32 oldSpot;
    u8 pad164[4];
    u8 dir;
    u8 pad169[3];
    u8 used;
};

// Stack copies of the by-value fixed-point arguments, in slot order.
struct Frame {
    s32 cellX;
    s32 cellZ;
    s32 origX;
    s32 divX;
    s32 origZ;
    s32 divZ;
    s32 posX;
    s32 posY;
};

extern "C" {
extern const u16 data_0212760c[];
s32 FX_Div(s32, s32);
void CGridObject_SetSize(u8 *, s32, s32);
void CObjectButton_SnapToWall(Item *);
u8 CObjectButton_CanPlaceAt(Item *, s32, s32, s32, s32);
void RoomGrid_PlaceActor(Thing *, s32, s32, s32, Map *);
void Sound_Play(s32);
void Palette_LoadBgData(void *, s32, s32);
void CPlacementMenu_LookAtWall(Room *, Thing *, s32);
void CObjectButton_AutoScroll(Item *);
}

static inline s32 Abs(s32 a) {
    a = a < 0 ? -a : a;
    return a;
}

static inline s32 Min(s32 a, s32 b) {
    return a < b ? a : b;
}

/* Moves a wall object: snaps it to the nearest wall within 6 cells, checks the spot and turns the camera toward
 * that wall. */
extern "C" void CObjectButton_DragOnWall(Item *self) {
    Room *room;
    s32 t;
    const V2 *scrollPos;
    s32 centerX;
    volatile Frame fr;
    s32 px;
    s32 py;
    s32 prevSpot;
    s32 bestDist;
    s32 x;
    s32 ok;
    s32 y;
    s32 halfHeight;
    s32 halfWidth;
    s32 centerY;
    s32 found;
    s32 j2;
    s32 j;
    s32 i;
    s32 dx;
    s32 dy;
    s32 dist;
    s32 ii;
    s32 xe;
    s32 spot;
    u8 dir;
    Map *roomMap;
    s32 *tab;
    Door *wall;
    s32 yEnd;
    s32 xEnd;
    s32 org;
    s32 org2;
    s32 row;
    Room *q;
    s32 sel;
    s32 col;
    s32 k;
    Room *q2;
    s32 k2;

    room      = self->room;
    scrollPos = room->useB ? &room->posB : &room->posA;
    bestDist  = 6;
    roomMap   = room->map;
    fr.posX = px = scrollPos->x;
    fr.posY = py = scrollPos->y;
    prevSpot     = self->spot;
    x            = ((self->px >> 12) + (self->ox >> 12) - 40 + (px >> 12)) >> 2;
    y            = ((self->py >> 12) + (self->oy >> 12) - 24 + (py >> 12)) >> 2;
    self->spot   = -1;
    halfHeight   = (self->hh << 1) >> 1;
    halfWidth    = (self->hw << 1) >> 1;
    centerX      = x + halfWidth;
    centerY      = y + halfHeight;
    found        = 0;
    for (j = centerY - 5; j <= centerY + 5; j++) {
        if (j >= 0 && j < roomMap->h) {
            for (i = centerX - 5; i <= centerX + 5; i++) {
                if (i >= 0 && i < roomMap->w) {
                    t = roomMap->Spots()[(u32) (j * roomMap->w + i)];
                    if ((u8) t != 0xff) {
                        dx   = Abs(centerX - i);
                        dy   = Abs(centerY - j);
                        dist = Min(dx, dy);
                        if (t == prevSpot || dist < bestDist) {
                            self->spot = t;
                            bestDist   = dist;
                            if (t == prevSpot) {
                                found = 1;
                                break;
                            }
                        }
                    }
                }
            }
            if (found) {
                break;
            }
        }
    }
    spot = self->spot;
    if (spot >= 0 && spot != prevSpot) {
        dir = roomMap->GetDoor(spot)->flags;
        ok  = 1;
        if (halfWidth != halfHeight && (self->dir & 1) != (dir & 1)) {
            ok = 0;
            for (j2 = y + halfWidth - 5; j2 <= y + halfWidth + 5; j2++) {
                if (j2 >= 0 && j2 < roomMap->h) {
                    for (ii = x + halfHeight - 5, xe = x + halfHeight + 5; ii <= xe; ii++) {
                        if (ii >= 0 && ii < roomMap->w) {
                            if ((u8) spot == roomMap->Spots()[(u32) (j2 * roomMap->w + ii)]) {
                                ok = 1;
                                break;
                            }
                        }
                    }
                    if (ok) {
                        break;
                    }
                }
            }
        }
        if (ok) {
            self->dir = dir;
            if (self->dir & 1) {
                CGridObject_SetSize(self->sub90, self->def->h, self->def->w);
            } else {
                CGridObject_SetSize(self->sub90, self->def->w, self->def->h);
            }
        } else {
            self->spot = prevSpot;
        }
    }
    self->x = x;
    self->y = y;
    if (self->spot >= 0) {
        tab  = roomMap->floors;
        wall = roomMap->GetDoor(tab, self->spot);
        yEnd = y + self->hh * 2;
        xEnd = x + self->hw * 2;
        if (wall->flags & 1) {
            self->used = y >= wall->lo && yEnd <= wall->hi + 1;
            if (self->used) {
                fr.cellX = 0x2000;
                fr.divX  = 0x2000;
                org      = roomMap->x;
                fr.origX = org;
                col      = FX_Div(wall->pos - org, 0x2000) >> 12;
                for (; y < yEnd; y++) {
                    if (self->spot != roomMap->Spots(tab)[(u32) (col + y * roomMap->w)]) {
                        self->used = 0;
                        break;
                    }
                }
            }
        } else {
            self->used = x >= wall->lo && xEnd <= wall->hi + 1;
            if (self->used) {
                fr.cellZ = 0x2000;
                fr.divZ  = 0x2000;
                org2     = roomMap->z;
                fr.origZ = org2;
                row      = FX_Div(wall->pos - org2, 0x2000) >> 12;
                for (; x < xEnd; x++) {
                    if (self->spot != roomMap->Spots(tab)[(u32) (x + row * roomMap->w)]) {
                        self->used = 0;
                        break;
                    }
                }
            }
        }
        if (self->used) {
            CObjectButton_SnapToWall(self);
            self->used = CObjectButton_CanPlaceAt(self, self->x, self->y, self->hw, self->hh);
        }
    } else {
        self->used = 0;
    }
    if (self->used) {
        RoomGrid_PlaceActor(self->thing, self->spot, (self->dir & 1) ? self->y : self->x, 0, self->room->map);
        self->thing->flags |= 1;
        if (self->oldX != self->x || self->oldY != self->y || self->oldSpot != self->spot) {
            Sound_Play(0x14e);
        }
        self->oldX    = self->x;
        self->oldY    = self->y;
        self->oldSpot = self->spot;
        self->attr    = (self->attr & ~0xf000) | 0xb000;
        q             = self->room;
        sel           = ((Door *) ((u8 *) roomMap->off + (s32) roomMap->Tiles()))[self->spot].floor;
        for (k = 0; k < q->map->n; k++) {
            *(u16 *) ((u8 *) q + (k + 3) * 2 + 0x28) = data_0212760c[(k == sel) + 3];
        }
        Palette_LoadBgData(q->pal, 0xf0, 0x10);
        CPlacementMenu_LookAtWall(self->room, self->thing, self->spot);
    } else {
        self->attr = (self->attr & ~0xf000) | 0xc000;
        q2         = self->room;
        for (k2 = 0; k2 < q2->map->n; k2++) {
            *(u16 *) ((u8 *) q2 + (k2 + 3) * 2 + 0x28) = data_0212760c[3];
        }
        Palette_LoadBgData(q2->pal, 0xf0, 0x10);
    }
    CObjectButton_AutoScroll(self);
}
