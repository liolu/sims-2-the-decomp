/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gTradingTexts;
extern u8 data_021278f4;
extern s32 gCardPages;
extern u8 gLoadSave[];

extern s32 Text_GetString(s32);
extern s32 Text_DrawLine(s32, s32, s32, s32, s32);
extern u8 *Mem_New(s32, s32, s32);
extern u8 *CActorSprite_CtorAlloc(u8 *, s32);
extern void CActorSprite_SetPaletteSlot(u8 *, s32);
extern void CActorSprite_SetResource(u8 *, void *);
extern void CActorSprite_SetPriority(u8 *, s32);
extern u8 *Mem_NewArray(s32, s32, s32);
extern void Mem_Set(u8 *, s32, s32);
extern s32 Card_HasPage(s32, s32, s32, s32);
extern void Card_ReadPage(s32, s32, s32, s32, u8 *, s32);
extern s32 Card_GetPageSize(s32, s32, s32);

/* Shows step 4: reads song number +0xC0 from the card (page types 2 and 3) and prepares to send its 0x4400 bytes,
 * with text 0x80B. */
void CTradingGame_StartSendSong(CTradingGame *self) {
    u8 positions[0x20];
    u8 *sprite;
    s32 textTile;
    s32 slot;
    s32 loaded;

    textTile                    = Text_DrawLine(1, 0x7f, 0xc, Text_GetString(0x7ea), 1);
    *(s32 *) (positions + 0x4)  = 0x50000;
    *(s32 *) (positions + 0x14) = 0x50000;
    *(s32 *) (positions + 0x0)  = 0xd2000;
    *(s32 *) (positions + 0x10) = 0xd2000;
    sprite                      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->unk_40 = sprite;
    CActorSprite_SetPaletteSlot(self->unk_40, 0);
    CActorSprite_SetResource(self->unk_40, &gTradingTexts);
    *(s32 *) (self->unk_40 + 0x50) = *(s32 *) (positions + 0x10);
    *(s32 *) (self->unk_40 + 0x54) = *(s32 *) (positions + 0x14);
    CActorSprite_SetPriority(self->unk_40, 2);
    *(s32 *) (positions + 0xc)  = 0x50000;
    *(s32 *) (positions + 0x1c) = 0x50000;
    *(s32 *) (positions + 0x8)  = 0xd2000;
    *(s32 *) (positions + 0x18) = 0xd2000;
    sprite                      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->unk_48 = sprite;
    CActorSprite_SetPaletteSlot(self->unk_48, 3);
    CActorSprite_SetResource(self->unk_48, &data_021278f4);
    *(s32 *) (self->unk_48 + 0x50) = *(s32 *) (positions + 0x18);
    *(s32 *) (self->unk_48 + 0x54) = *(s32 *) (positions + 0x1c);
    CActorSprite_SetPriority(self->unk_48, 1);
    Text_DrawLine(textTile, 0x35, 0x62, Text_GetString(0x80b), 0);
    sprite                          = self->unk_48;
    *(u32 *) (sprite + 4)           = *(u32 *) (sprite + 4) | 0x10;
    *(u8 **) (((u8 *) self) + 0xc4) = Mem_NewArray(0x4400, 3, 4);
    Mem_Set((u8 *) self->tradeData, 0, 0x4400);
    slot = self->chosenSlot;
    if (Card_HasPage(gCardPages, 2, *(s32 *) (gLoadSave + 0xa4), slot) != 0) {
        Card_ReadPage(gCardPages, 2, *(s32 *) (gLoadSave + 0xa4), slot, (u8 *) self->tradeData, 0);
        Card_ReadPage(gCardPages, 3, *(s32 *) (gLoadSave + 0xa4), slot,
                      (u8 *) self->tradeData + Card_GetPageSize(gCardPages, 2, 0), 0);
        loaded = 1;
    } else {
        loaded = 0;
    }
    if (loaded == 0) {
        return;
    }
    sprite                          = (u8 *) self->tradeData;
    self->transferDirection         = 0;
    *(u8 **) (((u8 *) self) + 0xb0) = sprite;
    *(u8 **) (((u8 *) self) + 0xb4) = sprite;
    *(u8 **) (((u8 *) self) + 0xb8) = sprite + 0x4400;
}
