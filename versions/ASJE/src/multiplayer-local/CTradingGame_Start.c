/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

extern u16 data_0212788c;
extern u16 data_02127888;
extern u8 *gGame;
extern u8 data_021278b4;
extern u8 data_021278c4;
extern u8 data_021278bc;

extern void Screen_SetVideoModeAndReset(s32);
extern void Bg_ResetAllLayers(void);
extern void Screen_SetDisplayBits(s32);
extern void Bg_SetControl(s32, U16One);
extern void Bg_ClearLayerWithTile(s32, s32);
extern U16Pair Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void Text_SetLayer(U16One);
extern void Text_SetFont(s32, s32, s32);
extern void CPopupManager_LoadGraphics(u8 *);
extern void CTradingGame_StartChooseType(u8 *);
extern void CTradingGame_StartChooseSong(u8 *);
extern void CTradingGame_StartChoosePainting(u8 *);
extern void CTradingGame_StartSendPainting(u8 *);
extern void CTradingGame_StartSendSong(u8 *);
extern void CTradingGame_StartReceive(u8 *);
extern void CTradingGame_StartSavePainting(u8 *);
extern void CTradingGame_StartSaveSong(u8 *);
extern void CTradingGame_StartWaitForPartner(u8 *);
extern u8 *Mem_New(s32, s32, s32);
extern u8 *CActorSprite_CtorAlloc(u8 *, s32);
extern void CActorSprite_SetPaletteSlot(u8 *, s32);
extern void CActorSprite_SetResource(u8 *, void *);
extern void CActorSprite_SetPriority(u8 *, s32);
extern s32 WH_GetLinkLevel(void);
extern void CActorSprite_SetFrame(u8 *, s32);

/* Sets up the trading screen (background 0x21F3, message tiles), shows step +0x28, then creates the link signal
 * icon (+0x2C) and the quit button (+0x30, +0x34). */
void CTradingGame_Start(CTradingGame *self) {
    u8 stackVars[0x3c];
    u8 *quadBytes;
    u16 *pairWords;
    u8 *sprite;
    CPopupManager *popup;

    Screen_SetVideoModeAndReset(0);
    Bg_ResetAllLayers();
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(2, *(U16One *) &data_0212788c);
    Bg_ClearLayerWithTile(2, 0);
    quadBytes    = stackVars + 0x38;
    quadBytes[0] = 0;
    quadBytes[1] = 0;
    quadBytes[2] = 0;
    quadBytes[3] = 0;
    pairWords    = (u16 *) (stackVars + 0x34);
    pairWords[0] = 0;
    pairWords[1] = 0;
    Bg_LoadFile(2, 0x21f3, 1, 0, 0, 0x100, *(U16Pair *) (stackVars + 0x34), *(U8Quad *) (stackVars + 0x38), 0);
    *(u16 *) (stackVars + 0) = data_02127888;
    Bg_SetControl(1, *(U16One *) (stackVars + 0));
    Bg_ClearLayerWithTile(1, 0);
    Text_SetLayer(*(U16One *) (stackVars + 0));
    Text_SetFont(3, 0, 0);
    ((u8 *) popup)    = gGame;
    popup->unk_D90    = 0;
    popup->unk_D94    = 4;
    popup->unk_D98    = 0x1d;
    popup->unk_DA0    = 0xf;
    popup->unk_D9C    = 0;
    popup->unk_DA4    = 1;
    popup->unk_DA5    = 0;
    popup->popupState = 0;
    CPopupManager_LoadGraphics(((u8 *) popup));
    switch (self->step) {
        case 0:
            CTradingGame_StartChooseType(((u8 *) self));
            break;
        case 1:
            CTradingGame_StartChooseSong(((u8 *) self));
            break;
        case 2:
            CTradingGame_StartChoosePainting(((u8 *) self));
            break;
        case 3:
            CTradingGame_StartSendPainting(((u8 *) self));
            break;
        case 4:
            CTradingGame_StartSendSong(((u8 *) self));
            break;
        case 5:
            CTradingGame_StartReceive(((u8 *) self));
            break;
        case 6:
            CTradingGame_StartSavePainting(((u8 *) self));
            break;
        case 7:
            CTradingGame_StartSaveSong(((u8 *) self));
            break;
        case 8:
            CTradingGame_StartWaitForPartner(((u8 *) self));
            break;
    }
    *(s32 *) (stackVars + 0x8)  = 0xb0000;
    *(s32 *) (stackVars + 0x20) = 0xb0000;
    *(s32 *) (stackVars + 0x4)  = 0;
    *(s32 *) (stackVars + 0x1c) = 0;
    sprite                      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->linkIconSprite = sprite;
    CActorSprite_SetPaletteSlot(self->linkIconSprite, 2);
    CActorSprite_SetResource(self->linkIconSprite, &data_021278b4);
    *(s32 *) (self->linkIconSprite + 0x50) = *(s32 *) (stackVars + 0x1c);
    *(s32 *) (self->linkIconSprite + 0x54) = *(s32 *) (stackVars + 0x20);
    CActorSprite_SetPriority(self->linkIconSprite, 2);
    sprite                      = self->linkIconSprite;
    *(u32 *) (sprite + 4)       = *(u32 *) (sprite + 4) | 0x10;
    *(s32 *) (stackVars + 0x10) = 0xac000;
    *(s32 *) (stackVars + 0x28) = 0xac000;
    *(s32 *) (stackVars + 0xc)  = 0xee000;
    *(s32 *) (stackVars + 0x24) = 0xee000;
    sprite                      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->quitPressedSprite = sprite;
    CActorSprite_SetPaletteSlot(self->quitPressedSprite, 1);
    CActorSprite_SetResource(self->quitPressedSprite, &data_021278c4);
    *(s32 *) (self->quitPressedSprite + 0x50) = *(s32 *) (stackVars + 0x24);
    *(s32 *) (self->quitPressedSprite + 0x54) = *(s32 *) (stackVars + 0x28);
    CActorSprite_SetPriority(self->quitPressedSprite, 2);
    sprite                      = self->quitPressedSprite;
    *(u32 *) (sprite + 4)       = *(u32 *) (sprite + 4) & ~1;
    *(s32 *) (stackVars + 0x18) = 0xac000;
    *(s32 *) (stackVars + 0x30) = 0xac000;
    *(s32 *) (stackVars + 0x14) = 0xee000;
    *(s32 *) (stackVars + 0x2c) = 0xee000;
    sprite                      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->quitSprite = sprite;
    CActorSprite_SetPaletteSlot(self->quitSprite, 4);
    CActorSprite_SetResource(self->quitSprite, &data_021278bc);
    *(s32 *) (self->quitSprite + 0x50) = *(s32 *) (stackVars + 0x2c);
    *(s32 *) (self->quitSprite + 0x54) = *(s32 *) (stackVars + 0x30);
    CActorSprite_SetPriority(self->quitSprite, 2);
    self->linkCheckTimer = 0;
    self->linkCheckTimer = self->linkCheckTimer + 1;
    self->linkCheckTimer = 0;
    self->linkLevel      = WH_GetLinkLevel();
    CActorSprite_SetFrame(self->linkIconSprite, (self->linkLevel + 1) & 0xff);
}
