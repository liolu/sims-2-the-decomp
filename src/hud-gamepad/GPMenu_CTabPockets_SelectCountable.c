/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void Text_ClearMapRow(s32 a, s32 b, s32 c);
void Text_SetFont(s32 a, s32 b, s32 c);
void *Text_GetString(s32 a);
s32 Text_DrawLine(s32 a, s32 b, s32 c, void *d, s32 e);
s32 Text_DrawWrapped(s32 a, s32 b, s32 c, s32 d, void *e, s32 f);
void Palette_LoadObjFile(s32 a, s32 b, s32 c);
void CActorSprite_SetResource(void *a, void *b);
extern u8 gActionButtonImages;

/* Shows the name (text 0x482 + countIndex) and description (0x34D + countIndex) of a counted item: bars, plates,
 * gourds, ship parts. */
void GPMenu_CTabPockets_SelectCountable(GPMenu_CTabPockets *self, s32 countIndex) {
    u8 scratch[0x1C];
    s32 nameTextId;
    s32 descTextId;
    void *title;
    void *name;
    void *ptr3;
    u8 *counter;
    u8 *sprite;

    nameTextId = countIndex + 0x482;
    descTextId = countIndex + 0x34D;
    Text_ClearMapRow(4, 1, 0x1B);
    Text_ClearMapRow(4, 2, 0x1B);
    Text_ClearMapRow(4, 4, 0x1B);
    Text_ClearMapRow(4, 5, 0x1B);
    Text_ClearMapRow(4, 6, 0x1F);
    Text_ClearMapRow(4, 7, 0x1F);
    Text_ClearMapRow(4, 8, 0x1F);
    Text_SetFont(3, 0, 0);

    if (nameTextId == 0) {
        title              = Text_GetString(0x72C);
        self->nextTextTile = Text_DrawLine(1, 0x80, 0xB, title, 1);
    } else {
        title              = Text_GetString(0x72C);
        self->nextTextTile = Text_DrawLine(1, 0x80, 0xB, title, 1);
        name               = Text_GetString(nameTextId);
        self->nextTextTile = Text_DrawLine(self->nextTextTile, 0x30, 0x22, name, 0);
    }

    Text_SetFont(0, 0, -1);
    ptr3               = Text_GetString(descTextId);
    self->nextTextTile = Text_DrawWrapped(self->nextTextTile, 0x30, 0x30, 0xC7, ptr3, 0);

    *(s32 *) (scratch + 0x04)              = 0x1000;
    *(s32 *) (scratch + 0x14)              = 0x1000;
    counter                                = (u8 *) self + countIndex * 4;
    counter                                = *(u8 **) (counter + 0x9C);
    *(s32 *) (scratch + 0x00)              = *(s32 *) (counter + 0x50) - 0x1000;
    *(s32 *) (scratch + 0x0C)              = *(s32 *) (scratch + 0x00);
    *(s32 *) (self->selectionFrame + 0x50) = *(s32 *) (scratch + 0x00);
    *(s32 *) (scratch + 0x08)              = 0xAA000;
    *(s32 *) (scratch + 0x10)              = 0xAA000;
    *(s32 *) (self->selectionFrame + 0x54) = 0xAA000;
    sprite                                 = (u8 *) self->itemFrame;
    *(s32 *) (sprite + 0x04)               = *(s32 *) (sprite + 0x04) & ~1;
    sprite                                 = self->selectionFrame;
    *(s32 *) (sprite + 0x04)               = *(s32 *) (sprite + 0x04) | 1;
    Palette_LoadObjFile(0x8A5, 0x50, 0x10);

    self->selectedItem = -1;
    sprite             = (u8 *) self->useButton;
    if (*(u8 *) (sprite + 0x94) != 0) {
        *(s32 *) (sprite + 0x14) = (*(s32 *) (sprite + 0x14) & ~0xF000) | 0x1000;
        CActorSprite_SetResource(sprite, (u8 *) &gActionButtonImages + ((*(u16 *) (sprite + 0x0A) << 1) + 2) * 8);
        *(u8 *) (sprite + 0x94) = 0;
    }
    sprite = (u8 *) self->discardButton;
    if (*(u8 *) (sprite + 0x94) == 0) {
        return;
    }
    *(s32 *) (sprite + 0x14) = (*(s32 *) (sprite + 0x14) & ~0xF000) | 0x1000;
    CActorSprite_SetResource(sprite, (u8 *) &gActionButtonImages + ((*(u16 *) (sprite + 0x0A) << 1) + 2) * 8);
    *(u8 *) (sprite + 0x94) = 0;
}
