/* compiler: 1.2/sp2p3 */
#include "classes.h"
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

extern u8 data_021424c4;
extern s32 gWirelessLobbyStatus;
extern u8 data_021424c0;
extern u16 gWirelessSharedSeed;
extern u8 data_021424c8;
extern u16 data_021278c4;
extern u16 data_021278c8;
extern u8 *gState;
extern u8 data_0212792c;
extern u8 data_0212790c;
extern u8 data_021278f4;

extern void Screen_SetVideoModeAndReset(s32);
extern void Bg_ResetAllLayers(void);
extern void Screen_SetDisplayBits(s32);
extern void Bg_SetControl(s32, U16One);
extern void Bg_ClearLayerWithTile(s32, s32);
extern U16Pair Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void Text_SetLayer(U16One);
extern void Text_LoadInkPalette(s32, s32, s32);
extern void Text_SetFont(s32, s32, s32);
extern s32 Text_GetString(s32);
extern s32 Text_DrawLine(s32, s32, s32, s32, s32);
extern void CWirelessLobby_CreateModeSprites(void *);
extern void CWirelessLobby_CreateHostSprites(void *);
extern void CWirelessLobby_StartHostList(void *);
extern void CWirelessLobby_StartClient(void *);
extern u8 *Mem_New(s32, s32, s32);
extern u8 *CActorSprite_CtorAlloc(u8 *, s32);
extern void CActorSprite_SetPaletteSlot(u8 *, s32);
extern void CActorSprite_SetResource(u8 *, void *);
extern void CActorSprite_SetPriority(u8 *, s32);
extern s32 WH_GetLinkLevel(void);
extern void CActorSprite_SetFrame(u8 *, s32);

/* Shows lobby step +0x24: choice texts (0x800 to 0x802, 0x7EC), waiting for the host (0x804 to 0x806), host list
 * or client, plus the link signal icon and the back button. */
void CWirelessLobby_Start(CWirelessLobby *self) {
    u8 stackVars[0x3c];
    u8 *quadBytes;
    u16 *pairWords;
    u8 *sprite;
    s32 textTile;

    if ((u8) self->resetOnStart == 1) {
        self->resetOnStart   = 0;
        self->step           = 0;
        data_021424c4        = 0;
        gWirelessLobbyStatus = 0;
        data_021424c0        = 0;
        gWirelessSharedSeed  = 0;
        data_021424c8        = 0;
    }
    Screen_SetVideoModeAndReset(0);
    Bg_ResetAllLayers();
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(1, *(U16One *) &data_021278c4);
    Bg_ClearLayerWithTile(1, 0);
    quadBytes    = stackVars + 0x38;
    quadBytes[0] = 0;
    quadBytes[1] = 0;
    quadBytes[2] = 0;
    quadBytes[3] = 0;
    pairWords    = (u16 *) (stackVars + 0x34);
    pairWords[0] = 0;
    pairWords[1] = 0;
    Bg_LoadFile(1, 0x21f3, 1, 0, 0, 0x100, *(U16Pair *) (stackVars + 0x34), *(U8Quad *) (stackVars + 0x38), 0);
    *(u16 *) (stackVars + 0) = data_021278c8;
    Bg_SetControl(0, *(U16One *) (stackVars + 0));
    Bg_ClearLayerWithTile(0, 0);
    Text_SetLayer(*(U16One *) (stackVars + 0));
    Text_LoadInkPalette(0x20, 0, 1);
    Text_SetFont(3, 0, 0);
    switch (self->step) {
        case 0:
            Text_DrawLine(1, 0x7f, 0xc, Text_GetString(0x7ea), 1);
            textTile = Text_DrawLine(0x29, 0x2f, 0x32, Text_GetString(0x802), 0);
            textTile = Text_DrawLine(textTile, 0x2f, 0x52, Text_GetString(0x801), 0);
            textTile = Text_DrawLine(textTile, 0x2f, 0x72, Text_GetString(0x800), 0);
            Text_DrawLine(textTile, 0x2f, 0x92, Text_GetString(0x7ec), 0);
            CWirelessLobby_CreateModeSprites(self);
            break;
        case 1:
        case 2:
        case 3:
            Bg_ClearLayerWithTile(0, 0);
            textTile = *(s32 *) (*(u8 **) (gState + 0x4000 + 0x79c) + 0x228);
            switch (textTile) {
                case 0:
                    textTile = 0x805;
                    break;
                case 1:
                    textTile = 0x806;
                    break;
                default:
                    textTile = 0x804;
                    break;
            }
            Text_DrawLine(1, 0x7f, 0xc, Text_GetString(textTile), 1);
            data_021424c8         = 0;
            self->shownPlayerMask = 0;
            CWirelessLobby_CreateHostSprites(self);
            break;
        case 4:
            CWirelessLobby_StartHostList(self);
            break;
        case 5:
            CWirelessLobby_StartClient(self);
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
    CActorSprite_SetResource(self->linkIconSprite, &data_0212792c);
    *(s32 *) (self->linkIconSprite + 0x50) = *(s32 *) (stackVars + 0x1c);
    *(s32 *) (self->linkIconSprite + 0x54) = *(s32 *) (stackVars + 0x20);
    CActorSprite_SetPriority(self->linkIconSprite, 1);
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
    self->backPressedSprite = sprite;
    CActorSprite_SetPaletteSlot(self->backPressedSprite, 1);
    CActorSprite_SetResource(self->backPressedSprite, &data_0212790c);
    *(s32 *) (self->backPressedSprite + 0x50) = *(s32 *) (stackVars + 0x24);
    *(s32 *) (self->backPressedSprite + 0x54) = *(s32 *) (stackVars + 0x28);
    CActorSprite_SetPriority(self->backPressedSprite, 1);
    sprite                      = self->backPressedSprite;
    *(u32 *) (sprite + 4)       = *(u32 *) (sprite + 4) & ~1;
    *(s32 *) (stackVars + 0x18) = 0xac000;
    *(s32 *) (stackVars + 0x30) = 0xac000;
    *(s32 *) (stackVars + 0x14) = 0xee000;
    *(s32 *) (stackVars + 0x2c) = 0xee000;
    sprite                      = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->backSprite = sprite;
    CActorSprite_SetPaletteSlot(self->backSprite, 4);
    CActorSprite_SetResource(self->backSprite, &data_021278f4);
    *(s32 *) (self->backSprite + 0x50) = *(s32 *) (stackVars + 0x2c);
    *(s32 *) (self->backSprite + 0x54) = *(s32 *) (stackVars + 0x30);
    CActorSprite_SetPriority(self->backSprite, 1);
    if (*(s32 *) (gState + 0x4000 + 0x79c) == 0) {
        return;
    }
    self->linkCheckTimer = 0;
    self->linkCheckTimer = self->linkCheckTimer + 1;
    self->linkCheckTimer = 0;
    self->linkLevel      = WH_GetLinkLevel();
    CActorSprite_SetFrame(self->linkIconSprite, (self->linkLevel + 1) & 0xff);
}
