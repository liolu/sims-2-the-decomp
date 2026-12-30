/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CActorSprite_SetResource();
extern u8 data_02127624[];
extern s32 data_02127648[];
extern u8 data_021276e4[];
extern u8 data_02127708[];
extern M2C_UNK data_02127740;

/* Sets the footprint size in cells (width = width, height = height) and picks the shape and position of the 4
 * corner sprites. */
void CGridObject_SetSize(CGridObject *self, s32 width, s32 height) {
    s32 i;
    u8 *corner;
    s32 widthIndex;
    s32 heightIndex;
    s32 piece;
    u32 attributes;
    s32 offsetX;
    s32 offsetY;

    self->pos.x = width + 1;
    self->pos.y = height + 1;
    self->drawFlags |= 1;
    self->tileCacheIndex = 3;
    CActorSprite_SetResource(self, &data_02127740);
    corner      = ((u8 *) self);
    widthIndex  = width - 1;
    heightIndex = height - 1;
    i           = 0;
    do {
        piece      = data_02127708[widthIndex * 8 + i * 2];
        attributes = *(u32 *) (data_021276e4 + piece * 12 + data_02127708[heightIndex * 8 + i * 2 + 1] * 4);
        i++;
        *(u16 *) (corner + 0x80) = (u16) attributes;
        *(u16 *) (corner + 0x82) = (u16) (attributes >> 16);
        *(u16 *) (corner + 0x84) = (u16) (((u32 *) data_02127624)[piece] | 0xC00);
        corner += 6;
    } while (i < 4);
    offsetX = data_02127648[widthIndex];
    *(u16 *) &self->rot.y += offsetX;
    *(u16 *) &self->rot.y |= 0x1000;
    offsetY = data_02127648[heightIndex];
    *(u16 *) &self->rot.z += offsetY;
    *(u16 *) ((u8 *) self + 0x8E) |= 0x2000;
    *(u16 *) ((u8 *) self + 0x92) += offsetY;
    *(u16 *) &self->scale.y += offsetX;
    *(u16 *) &self->scale.y |= 0x3000;
}
