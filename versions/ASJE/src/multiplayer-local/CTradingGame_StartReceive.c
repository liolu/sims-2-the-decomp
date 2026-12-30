/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gTradingTexts;
extern u8 data_021278f4;
extern u8 *gState;

extern s32 Text_GetString(s32);
extern s32 Text_DrawLine(s32, s32, s32, s32, s32);
extern u8 *Mem_New(s32, s32, s32);
extern u8 *CActorSprite_CtorAlloc(u8 *, s32);
extern void CActorSprite_SetPaletteSlot(u8 *, s32);
extern void CActorSprite_SetResource(u8 *, void *);
extern void CActorSprite_SetPriority(u8 *, s32);
extern s32 WH_IsHost(void);
extern s32 WH_GetCurrentAid(void);
extern void Text_SetStringParam(u8 *, s32);

static inline u8 *GetPlayer(s32 idx) {
    u8 *g = *(u8 **) (gState + 0x479c);
    if (idx < 0) {
        idx = WH_GetCurrentAid();
    }
    return g + 0x220 + idx * 0x44;
}

/* Shows step 5: wait icon and "Waiting for" text (0x80C) with the player's name, before receiving the traded item. */
void CTradingGame_StartReceive(CTradingGame *self) {
    u8 positions[0x20];
    u8 *sprite;
    s32 textTile;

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
    sprite                = self->unk_48;
    *(u32 *) (sprite + 4) = *(u32 *) (sprite + 4) | 0x10;
    Text_SetStringParam(GetPlayer(WH_IsHost()) + 0x14, 0);
    Text_DrawLine(textTile, 0x35, 0x62, Text_GetString(0x80c), 0);
}
