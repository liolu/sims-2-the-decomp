/* compiler: 1.2/sp2p3 -pragma "opt_dead_assignments off" */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 x;
    s32 y;
} V2;

void CObjectButton_DragOnWall(u8 *a);
u8 CObjectButton_CanPlaceAt(u8 *a, s32 x, s32 y, s32 w, s32 h);
void RoomGrid_PlaceActor(s32 a, s32 b, s32 c, s32 d, s32 e);
void Sound_Play(s32 a);
void Palette_LoadBgData(void *a, s32 b, s32 c);
void CObjectButton_AutoScroll(u8 *a);

extern u16 data_0212760c[];

/* Moves a piece of furniture over the 4-pixel cells of the plan, checks the spot, colors the footprint and shows
 * the 3D actor; wall objects are handled separately. */
void CObjectButton_DragOnGrid(CObjectButton *self) {
    s32 cellX;
    s32 cellY;
    u8 *roomMap;
    u8 *menu;
    V2 *scrollPos;
    u8 *r;
    s32 j;
    u8 *q;
    s32 i;
    volatile V2 p; // volatile: dead copy of the position kept on the stack
    u8 floorIndex;
    u8 *tileData;
    s32 idx;

    if (*(s32 *) ((u8 *) self->interactable + 0x30) == 1) {
        CObjectButton_DragOnWall(((u8 *) self));
        return;
    }
    menu    = self->menu;
    roomMap = *(u8 **) (menu + 0x140);
    if (*(u8 *) (menu + 0x58) != 0) {
        scrollPos = (V2 *) (menu + 0x50);
    } else {
        scrollPos = (V2 *) (menu + 0x48);
    }
    p.x                              = scrollPos->x;
    p.y                              = scrollPos->y;
    cellX                            = ((self->pos.z >> 12) + (self->grabOffsetX >> 12) - 40 + (scrollPos->x >> 12)) >> 2;
    cellY                            = ((self->rot.x >> 12) + (self->grabOffsetY >> 12) - 24 + (scrollPos->y >> 12)) >> 2;
    *(u8 *) (((u8 *) self) + 0x16c)  = CObjectButton_CanPlaceAt(((u8 *) self), cellX, cellY, *(s32 *) (((u8 *) self) + 0x108),
                                                                *(s32 *) (((u8 *) self) + 0x10c));
    *(s32 *) (((u8 *) self) + 0x14c) = cellX;
    self->cellY                      = cellY;
    if (self->canPlace != 0) {
        RoomGrid_PlaceActor((s32) self->roomActor, cellX, cellY, self->direction, *(s32 *) (self->menu + 0x140));
        *(u32 *) ((u8 *) self->roomActor + 4) |= 1;
        if (self->oldCellX != cellX || self->oldCellY != cellY) {
            Sound_Play(0x14e);
        }
        self->oldCellX      = cellX;
        self->oldCellY      = cellY;
        self->footprintAttr = (self->footprintAttr & ~0xf000) | 0xb000;
        q                   = self->menu;
        i                   = *(u8 *) (roomMap + 0x14);
        tileData            = roomMap + 0x1c;
        idx                 = cellY * *(u16 *) (roomMap + 0xc) + cellX;
        tileData += i * 4;
        floorIndex = *(u8 *) (idx + (s32) tileData);
        for (i = 0; i < *(u8 *) (*(u8 **) (q + 0x140) + 0x14); i++) {
            *(u16 *) (q + (i + 3) * 2 + 0x28) = data_0212760c[(i == floorIndex) + 3];
        }
        Palette_LoadBgData(q + 0x28, 0xf0, 0x10);
    } else {
        self->footprintAttr = (self->footprintAttr & ~0xf000) | 0xc000;
        r                   = self->menu;
        for (j = 0; j < *(u8 *) (*(u8 **) (r + 0x140) + 0x14); j++) {
            *(u16 *) (r + (j + 3) * 2 + 0x28) = data_0212760c[3];
        }
        Palette_LoadBgData(r + 0x28, 0xf0, 0x10);
    }
    CObjectButton_AutoScroll(((u8 *) self));
}
