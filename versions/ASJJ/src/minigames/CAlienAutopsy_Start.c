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

void Pocket_AddItem(u8 *a, s32 b);
void Bg_SetControl(s32 a, U16One b);
U16Pair Bg_LoadFile(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, U16Pair g, U8Quad h, s32 i);
void Bg_ClearLayerByControl(void *a);
void Bg_LoadFileWithControl(U16One a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, U16Pair h, U8Quad i, s32 j);
s32 Bg_GetTileAddress(s32 a, s32 b);
void Mem_Set(s32 a, s32 b, s32 c);
u16 *Bg_GetMapBlockAddress(s32 a);
s32 RomBin_Load(s32 a);
void Text_LoadInkPalettes(s32 a, s32 b, s32 c, s32 d, s32 e);
void Oam_LoadPaletteSlot(s32 a, void *b);
void Palette_LoadObjData(s32 a, s32 b, s32 c);
void Palette_LoadBgFileAt(s32 a, s32 b, s32 c, s32 d);
s32 Mem_New(s32 a, s32 b, s32 c);
s32 Palette_StartAnimation(s32 a, s32 b, s32 c, void *d, s32 e);
s32 Text_GetString(s32 a);
void Text_SetFirstNumber(s32 a);
void Text_SetFont(s32 a, s32 b, s32 c);
s32 CActorSprite_CreateText(void *a);
void CActorSprite_CenterTextAt(s32 a, s32 b, s32 c);
void CActorSprite_SetPriority(s32 a, s32 b);
s32 SpriteGroup_Ctor(s32 a, s32 b);
void SpriteGroup_AddFromTable(s32 a, void *b, s32 c);
void Screen_SetBlendPlanes(s32 a, s32 b);
void Screen_SetBlendAlpha(s32 a, s32 b);
void CAlienAutopsy_LoadOrgans(u8 *a, s32 b);
void CAlienAutopsy_SetButtonState(u8 *a, s32 b, s32 c);
extern u8 *gState;
extern u8 *gGame;
extern u16 data_ov000_0214e49c;
extern u16 data_ov000_0214e490;
extern u16 data_ov000_0214e488;
extern u8 data_ov000_0214e680[4];
extern u16 data_ov000_0214e494;
extern u8 data_ov000_0214e498;
extern u32 gScreen;
extern u8 data_ov000_0214e6ac;
extern u8 data_ov000_0214e4a0[2];
extern u8 data_ov000_0214e534;

/* Starts the autopsy: loads backgrounds 0x220, 0x21F, 0x225 and the sprites; on the 50th game (counter State+0x52)
 * gives object 0xA2 and shows text 0xC21. */
void CAlienAutopsy_Start(CAlienAutopsy *self) {
    s32 textHandle;
    volatile s32 animTime;
    U8Quad q3;
    U16Pair p1;
    U8Quad q1;
    U16Pair p2;
    U8Quad q2;
    U16Pair p3;
    GameState *state;
    u8 *quadBytes;
    u16 *halfPtr;
    s32 i;
    s32 result;
    s32 *tbl;
    s32 paletteBase;
    u8 *popup;

    ((u8 *) state) = gState;
    if (state->autopsyCount < 0x32) {
        state->autopsyCount = state->autopsyCount + 1;
        ((u8 *) state)      = gState;
        if (state->autopsyCount >= 0x32) {
            Pocket_AddItem(state->player, 0xa2);
            popup                                        = gGame;
            ((CPopupManager *) popup)->pendingPopupText  = 0xc21;
            ((CPopupManager *) popup)->pendingPopupTitle = -1;
            popup[0xe40]                                 = 0;
        }
    }
    Bg_SetControl(3, *(U16One *) &data_ov000_0214e49c);
    quadBytes    = (u8 *) &q1;
    quadBytes[0] = 0;
    quadBytes[1] = 0;
    quadBytes[2] = 0;
    quadBytes[3] = 0;
    halfPtr      = (u16 *) &p1;
    halfPtr[0]   = 0;
    halfPtr[1]   = 0;
    Bg_LoadFile(3, 0x220, 0, 0, 0, 0, p1, q1, 0);
    Bg_SetControl(2, *(U16One *) &data_ov000_0214e490);
    quadBytes    = (u8 *) &q2;
    quadBytes[0] = 0;
    quadBytes[1] = 0;
    quadBytes[2] = 0;
    quadBytes[3] = 0;
    halfPtr      = (u16 *) &p2;
    halfPtr[0]   = 0;
    halfPtr[1]   = 0;
    Bg_LoadFile(2, 0x21f, 1, 0, 0, 0, p2, q2, 1);
    Bg_ClearLayerByControl(&data_ov000_0214e488);
    q3              = *(U8Quad *) data_ov000_0214e680;
    ((u8 *) &q3)[1] = 0;
    halfPtr         = (u16 *) &p3;
    halfPtr[0]      = 0;
    halfPtr[1]      = 0;
    Bg_LoadFileWithControl(*(U16One *) &data_ov000_0214e488, 0x225, 1, 0, 0, 0, 0, p3, q3, 1);
    Bg_SetControl(1, *(U16One *) &data_ov000_0214e494);
    result                                  = Bg_GetTileAddress(((u32) (data_ov000_0214e494 << 27)) >> 29, 0);
    *(s32 *) ((u8 *) self + 0xc000 + 0x9e0) = result;
    Mem_Set(*(s32 *) ((u8 *) self + 0xc000 + 0x9e0), 0, 0x6000);
    result = ((u32) (data_ov000_0214e494 << 19)) >> 27;
    i      = 0;
    do {
        halfPtr    = Bg_GetMapBlockAddress(result);
        halfPtr[i] = i | 0x1000;
        i += 1;
    } while (i < 0x300);
    Mem_Set((s32) ((u8 *) self + 0x120), 0, 0xc000);
    Mem_Set((s32) ((u8 *) self + 0x28), 0, 0x30);
    self->parasiteFile = RomBin_Load(0x13a3);
    self->bodySpans    = RomBin_Load(0x25);
    Text_LoadInkPalettes(1, 0x2e, 0x2e, 0x2e, 0);
    Oam_LoadPaletteSlot(0xa, &data_ov000_0214e498);
    Palette_LoadObjData((gScreen << 10) + 0x5000000, 0, 4);

    Palette_LoadBgFileAt(0x221, 0x20, 0x10, 0x10);
    result = Mem_New(0x18, 3, 4);
    if (result != 0) {
        animTime    = 0x88;
        i           = RomBin_Load(0x221);
        paletteBase = (gScreen << 10) + 0x5000000;
        result      = Palette_StartAnimation(result, paletteBase + 0x34, i + 0x14, &data_ov000_0214e6ac, animTime);
    }
    *(s32 *) ((u8 *) self + 0xc000 + 0x9e4) = result;
    textHandle                              = Text_GetString(0x1c);
    Text_SetFirstNumber(0);
    Text_SetFont(3, 0, 0);
    result                                  = CActorSprite_CreateText(&textHandle);
    *(s32 *) ((u8 *) self + 0xc000 + 0x9e8) = result;
    CActorSprite_CenterTextAt(*(s32 *) ((u8 *) self + 0xc000 + 0x9e8), data_ov000_0214e4a0[0], data_ov000_0214e4a0[1]);
    CActorSprite_SetPriority(*(s32 *) ((u8 *) self + 0xc000 + 0x9e8), 2);
    result = Mem_New(8, 0, 4);
    if (result != 0) {
        result = SpriteGroup_Ctor(result, 0xe);
    }
    *(s32 *) (((u8 *) self) + 0x24) = result;
    SpriteGroup_AddFromTable((s32) self->spriteGroup, &data_ov000_0214e534, 0xe);
    i = 0;
    do {
        CActorSprite_SetPriority(((s32 *) *(s32 **) self->spriteGroup)[i], 2);
        i += 1;
    } while (i < 10);
    i = 10;
    do {
        tbl = (s32 *) *(s32 **) self->spriteGroup;
        ((u32 *) tbl[i])[1] &= ~1;
        CActorSprite_SetPriority(((s32 *) *(s32 **) self->spriteGroup)[i], 0);
        i += 1;
    } while (i < 13);
    CActorSprite_SetPriority(((s32 *) *(s32 **) self->spriteGroup)[0xd], 2);
    Screen_SetBlendPlanes(2, 0x3d);
    Screen_SetBlendAlpha(0xe, 4);
    *(s32 *) ((u8 *) self + 0xc000 + 0x9f0) = 0x1388;
    *((u8 *) self + 0xc000 + 0x9f7)         = 0;
    *((u8 *) self + 0xc000 + 0x9f4)         = 0;
    *((u8 *) self + 0xc000 + 0x9f5)         = 0;
    *((u8 *) self + 0xc000 + 0x9f6)         = 0;
    *(s32 *) ((u8 *) self + 0xc000 + 0x9ec) = 0;
    *((u8 *) self + 0xc000 + 0x9ff)         = 3;
    CAlienAutopsy_LoadOrgans(((u8 *) self), *(((u8 *) self) + 0xc000 + 0x9f6));
    i = 5;
    do {
        CAlienAutopsy_SetButtonState(((u8 *) self), i, i == 5 ? 1 : 0);
        i += 1;
    } while (i < 10);
}
