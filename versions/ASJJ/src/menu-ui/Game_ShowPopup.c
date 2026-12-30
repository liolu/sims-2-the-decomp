/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
#include "nds_regs.h"

typedef struct {
    u16 v;
} U16One;

extern s32 gScreen;
extern u8 gActorLists;
extern void *gPad;
extern GameWorld *gWorld;

void Screen_PushCurrent(s32);
s32 Text_GetString(s32);
s32 Text_ExpandParams(s32, void *);
void Mem_Copy(void *, s32, s32);
void Palette_LoadBgFile(s32, s32, s32);
void Text_LoadInkPalette(s32, s32, s32);
void Palette_LoadBgData(s32, s32, s32);
void Text_SaveLayer(void);
void Text_SaveFont(void);
void Text_SetLayer(U16One);
void Text_SetFont(s32, s32, s32);
u8 Bg_IsLayerVisible(s32);
u16 Bg_GetControl(s32);
void Bg_SetControlHidden(s32, U16One);
void Bg_ShowLayer(s32);
void Bg_HideLayer(s32);
void CPopupManager_BuildWindow(void *);
void *CListManager_GetHead(s32);
void Bg_GetScroll(s32, void *, void *);
void Bg_SetScrollX(s32, s32);
void Screen_PopCurrent(void);
void State_SetInputLock(s32, s32, s32);
void Sound_Play(s32);

/* Shows bytes message: textId = textId, titleId = title (-1 none), buttons = buttons (0 or 1 bytes single one, 2
 * both, 3 none), popupNumber = popupNumber kept at +0x14, isAnimated = animation. Sound 0x163. */
void Game_ShowPopup(void *game, s32 textId, s32 titleId, s32 buttons, s32 popupNumber, u8 isAnimated) {
    u8 *bytes = (u8 *) game;
    u16 sp0;
    s32 isKeyDown;
    u32 keys;
    void *node;

    Screen_PushCurrent(1);
    ((CPopupManager *) bytes)->popupButtons = buttons;
    ((CPopupManager *) bytes)->popupId      = popupNumber;
    ((CPopupManager *) bytes)->unk_550      = 0xA0;
    ((CPopupManager *) bytes)->unk_534      = Text_ExpandParams(Text_GetString(textId), bytes + 0x34);
    if (titleId < 0) {
        ((CPopupManager *) bytes)->unk_538 = 0;
    } else {
        ((CPopupManager *) bytes)->unk_538 = Text_ExpandParams(Text_GetString(titleId), bytes + 0x434);
    }
    if (((CPopupManager *) bytes)->unk_DA5 != 0) {
        Mem_Copy(bytes + 0xD58, (gScreen << 0xA) + HW_BG_PLTT + (((CPopupManager *) bytes)->unk_DA0 << 5), 0x20);
    }
    Palette_LoadBgFile(0x21E8, ((CPopupManager *) bytes)->unk_DA0 << 4, 0x10);
    Text_LoadInkPalette(0x20, 0, 0);
    Palette_LoadBgData((gScreen << 0xA) + HW_BG_PLTT, ((CPopupManager *) bytes)->unk_DA0 << 4, 4);
    Text_SaveLayer();
    Text_SaveFont();
    Text_SetLayer(*(U16One *) &((CPopupManager *) bytes)->unk_6);
    Text_SetFont(3, 0, -1);
    ((CPopupManager *) bytes)->unk_1A = Bg_IsLayerVisible(0);
    sp0                               = Bg_GetControl(0);
    Bg_SetControlHidden(((CPopupManager *) bytes)->unk_D90, *(U16One *) &sp0);
    if (((CPopupManager *) bytes)->unk_1A != 0) {
        Bg_ShowLayer(((CPopupManager *) bytes)->unk_D90);
    } else {
        Bg_HideLayer(((CPopupManager *) bytes)->unk_D90);
    }
    Bg_SetControlHidden(0, *(U16One *) &((CPopupManager *) bytes)->unk_6);
    Bg_HideLayer(0);
    CPopupManager_BuildWindow(game);
    node = CListManager_GetHead((s32) ((u8 *) &gActorLists + gScreen * 0x34));
    while (node != 0) {
        u8 *q            = *(u8 **) node;
        *(u32 *) (q + 4) = *(u32 *) (q + 4) | 0x2000000;
        node             = *(void **) ((u8 *) node + 4);
    }
    if (isAnimated != 0) {
        ((CPopupManager *) bytes)->popupState = 1;
        ((CPopupManager *) bytes)->unk_1C     = 0;
        ((CPopupManager *) bytes)->unk_20     = 8;
    } else {
        ((CPopupManager *) bytes)->popupState = 2;
        ((CPopupManager *) bytes)->unk_1C     = 0;
        ((CPopupManager *) bytes)->unk_20     = 0;
    }
    ((CPopupManager *) bytes)->unk_D8C = 0;
    ((CPopupManager *) bytes)->unk_19  = 0;
    keys                               = *(u16 *) ((u8 *) gPad + 2);
    isKeyDown                          = 0;
    if (keys & 1) {
        isKeyDown = 1;
    }
    if (isKeyDown == 0) {
        isKeyDown = (keys & 2) != 0;
    }
    ((CPopupManager *) bytes)->unk_D8F = isKeyDown == 0;
    ((CPopupManager *) bytes)->unk_D8E = 0;
    if (((CPopupManager *) bytes)->unk_DA4 != 0) {
        *(volatile u16 *) REG_BLDCNT_SUB = 0xDE;
        *(volatile u16 *) REG_BLDY_SUB   = 0;
    }
    Bg_GetScroll(0, (u8 *) &((CPopupManager *) bytes)->unk_D78, (u8 *) &((CPopupManager *) bytes)->unk_D7C);
    Bg_SetScrollX(0, (-(0x80 - (((CPopupManager *) bytes)->unk_550 >> 1))) << 16);
    if (buttons == 3) {
        ((CPopupManager *) bytes)->unk_30 = 0x5A;
    } else {
        ((CPopupManager *) bytes)->unk_30 = 0;
    }
    Screen_PopCurrent();
    ((CPopupManager *) bytes)->unk_D80 = *(volatile u16 *) REG_WININ_SUB;
    ((CPopupManager *) bytes)->unk_D82 = *(volatile u16 *) REG_WINOUT_SUB;
    ((CPopupManager *) bytes)->unk_D84 = ((CPopupManager *) bytes)->unk_D80 | 0x101;
    if ((((CPopupManager *) bytes)->unk_D80 & 1) == 0) {
        ((CPopupManager *) bytes)->unk_D84 = ((CPopupManager *) bytes)->unk_D84 & ~(1 << ((CPopupManager *) bytes)->unk_D90);
    }
    if ((((CPopupManager *) bytes)->unk_D80 & 0x100) == 0) {
        ((CPopupManager *) bytes)->unk_D84 =
            ((CPopupManager *) bytes)->unk_D84 & ~(1 << (((CPopupManager *) bytes)->unk_D90 + 8));
    }
    ((CPopupManager *) bytes)->unk_D86 = ((CPopupManager *) bytes)->unk_D82 | 0x101;
    if ((((CPopupManager *) bytes)->unk_D82 & 1) == 0) {
        ((CPopupManager *) bytes)->unk_D86 = ((CPopupManager *) bytes)->unk_D86 & ~(1 << ((CPopupManager *) bytes)->unk_D90);
    }
    if ((((CPopupManager *) bytes)->unk_D82 & 0x100) == 0) {
        ((CPopupManager *) bytes)->unk_D86 =
            ((CPopupManager *) bytes)->unk_D86 & ~(1 << (((CPopupManager *) bytes)->unk_D90 + 8));
    }
    if ((s32) gWorld->player != 0) {
        State_SetInputLock((s32) gWorld->player, 1, 0);
    }
    Sound_Play(0x163);
}
