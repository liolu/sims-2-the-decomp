/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} S16;

extern void Bg_ClearLayer(s32);
extern void Bg_HideLayer(s32);
extern void Bg_ShowLayer(s32);
extern void Bg_SetControlHidden(s32, S16);
extern void Text_SetFirstString(u8 *);
extern s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
extern s32 Text_DrawNextLine(s32, s32, s32, s32, u8 **, s32, s32 *);
extern void Text_SetFont(s32, s32, s32);
extern void Text_FormatNumber(s32, u8 *);
extern u8 *Text_GetString(s32);
extern u8 *ObjectDef_GetObject(s32);
extern u8 *ObjectDef_GetEntry(s32);
extern GameState *gState;
extern s16 data_ov002_0214c0e0[];
extern S16 data_ov002_0214c0d4[];

/* Redraws the shop texts: money, name, description and price of the chosen item; enables buying (+0x25D). Item
 * 0x16D is half price on August 7. */
void CBuyMenu_DrawText(CBuyMenu *self, s32 *textCursor) {
    s32 buyWrap;
    u8 *buyDesc;
    s32 sellWrap;
    u8 *sellDesc;
    u8 moneyText[32];
    u8 priceText[32];
    u8 valueText[32];
    u8 i;
    s32 kind;
    u32 total;
    s32 price;
    u8 *itemDef;
    s16 value;
    u8 *today;

    Bg_ClearLayer(0);
    Text_SetFont(3, 0, -1);
    self->canTrade    = 0;
    self->hasPrevPage = 0;
    self->hasNextPage = 0;
    *textCursor       = Text_DrawLine(*textCursor, 10, 7, Text_GetString(0x9d6), 0);
    Text_FormatNumber(*(s32 *) ((u8 *) gState + 0x2000 + 0xf60), moneyText);
    Text_SetFirstString(moneyText);
    *textCursor = Text_DrawLine(*textCursor, 0x9d, 7, Text_GetString(0x1c), 0);
    kind        = self->shopKind;
    *textCursor =
        Text_DrawLine(*textCursor, data_ov002_0214c0e0[kind * 2], data_ov002_0214c0e0[kind * 2 + 1], Text_GetString(0x957), 1);
    if (self->shopKind == 0) {
        *textCursor = Text_DrawLine(*textCursor, 0x93, 0xa3, Text_GetString(0x958), 1);
    }
    if (self->shopKind == 0) {
        if (self->firstVisible > 0) {
            self->hasPrevPage = 1;
        }
    }
    if (self->shopKind == 0) {
        total = self->itemCount;
        if (total > 4) {
            if (self->firstVisible < (s32) (total - 3)) {
                self->hasNextPage = 1;
            }
        }
    }
    Bg_HideLayer(1);
    if (self->selectionMode == 1) {
        if (self->shopKind == 0) {
            Bg_ShowLayer(1);
            Bg_SetControlHidden(1, data_ov002_0214c0d4[0]);
        }
        itemDef     = ObjectDef_GetEntry(*(s32 *) ((u8 *) self + self->selectedSlot * 4 + 0x3c));
        *textCursor = Text_DrawLine(*textCursor, 10, 0x1b, Text_GetString(*(u16 *) (itemDef + 8)), 0);
        buyWrap     = 0x7fffffff;
        buyDesc     = Text_GetString(*(s32 *) ((u8 *) self + self->selectedSlot * 4 + 0x3c) + 0x2fb);
        i           = 0;
        Text_SetFont(0, 0, -1);
        if (*buyDesc != 0) {
            do {
                *textCursor = Text_DrawNextLine(*textCursor, 10, i * 10 + 0x2b, 0xeb, &buyDesc, 0, &buyWrap);
                i           = i + 1;
            } while (*buyDesc != 0);
        }
        Text_SetFont(3, 0, -1);
        itemDef = ObjectDef_GetObject(*(s32 *) ((u8 *) self + self->selectedSlot * 4 + 0x3c) - 0x3b);
        price   = *(s16 *) (itemDef + 0xe) * 2;
        if (*(s32 *) ((u8 *) self + self->selectedSlot * 4 + 0x3c) == 0x16d) {
            today = gState->date;
            if (*(s32 *) (today + 4) == 8) {
                if ((u16) * (s32 *) (today + 8) == 7) {
                    price = price / 2;
                }
            }
        }
        if (*(s32 *) ((u8 *) gState + 0x2000 + 0xf60) >= price) {
            if (*(s32 *) ((u8 *) gState + 0x2000 + 0x15c) < 6) {
                self->canTrade = 1;
            }
        }
        Text_FormatNumber(price, priceText);
        Text_SetFirstString(priceText);
        *textCursor = Text_DrawLine(*textCursor, 0x9d, 0x1b, Text_GetString(0x1c), 0);
    }
    if (self->selectionMode != 2) {
        return;
    }
    if (self->shopKind == 0) {
        Bg_ShowLayer(1);
        Bg_SetControlHidden(1, data_ov002_0214c0d4[1]);
    }
    itemDef     = ObjectDef_GetEntry(*(u16 *) ((u8 *) gState + self->selectedSlot * 2 + 0x28) + 0x3b);
    *textCursor = Text_DrawLine(*textCursor, 10, 0x1b, Text_GetString(*(u16 *) (itemDef + 8)), 0);
    sellWrap    = 0x7fffffff;
    sellDesc    = Text_GetString(*(u16 *) ((u8 *) gState + self->selectedSlot * 2 + 0x28) + 0x336);
    Text_SetFont(0, 0, -1);
    i = 0;
    if (*sellDesc != 0) {
        do {
            *textCursor = Text_DrawNextLine(*textCursor, 10, i * 10 + 0x2b, 0xeb, &sellDesc, 0, &sellWrap);
            i           = i + 1;
        } while (*sellDesc != 0);
    }
    Text_SetFont(3, 0, -1);
    itemDef = ObjectDef_GetObject(*(u16 *) ((u8 *) gState + self->selectedSlot * 2 + 0x28));
    value   = *(s16 *) (itemDef + 0xe);
    Text_FormatNumber(value, valueText);
    Text_SetFirstString(valueText);
    *textCursor = Text_DrawLine(*textCursor, 0x9d, 0x1b, Text_GetString(0x1c), 0);
    if (value <= 0) {
        return;
    }
    if (self->vendorId == 0x33) {
        self->canTrade = 1;
    }
}
