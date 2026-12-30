/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
#include "nds_regs.h"

typedef struct {
    u16 v;
} U16One;

void Screen_PushCurrent(s32);
void Palette_LoadBgData(void *, s32, s32);
u16 Bg_GetControl(s32);
void Bg_SetControlHidden(s32, U16One);
void Bg_SetScroll(s32, s32, s32);
void Bg_HideLayer(s32);
void Bg_ShowLayer(s32);
void *CListManager_GetHead(s32);
void Text_RestoreLayer(void);
void Text_RestoreFont(void);
void Screen_PopCurrent(void);
s32 State_SetInputLock(s32, s32, s32);
extern s32 gScreen;
extern u8 gActorLists;
extern GameWorld *gWorld;

/* After a message closes, restores palette, layers, scroll, windows, font, paused actors and player controls; sets
 * +0x19 to 1 to notify the menu. */
void CPopupManager_RestoreScreen(void *self) {
    CPopupManager *bytes;
    u16 bgControl;
    void *node;
    void *actor;
    u8 *gp;
    s32 hero;

    ((u8 *) bytes) = (u8 *) self;
    Screen_PushCurrent(1);
    bytes->popupState = 0;
    bytes->unk_1C     = 0;
    bytes->unk_20     = 0;
    bytes->unk_19     = 1;
    if (bytes->unk_DA5 != 0) {
        Palette_LoadBgData((u8 *) bytes + 0xD58, bytes->unk_DA0 * 0x10, 0x10);
    }
    bgControl = Bg_GetControl(bytes->unk_D90);
    Bg_SetControlHidden(0, *(U16One *) &bgControl);
    Bg_SetScroll(0, bytes->unk_D78, bytes->unk_D7C);
    Bg_HideLayer(bytes->unk_D90);
    if (bytes->unk_1A != 0) {
        Bg_ShowLayer(0);
    } else {
        Bg_HideLayer(0);
    }
    *(volatile s16 *) 0x04001010 = (s16) (bytes->unk_D78 >> 16);
    *(volatile s16 *) 0x04001012 = (s16) (bytes->unk_D7C >> 16);
    if (bytes->unk_DA4 != 0) {
        *(volatile s16 *) REG_BLDCNT_SUB = 0;
    }
    node = CListManager_GetHead((gScreen * 0x34) + (s32) &gActorLists);
    if (node != NULL) {
        do {
            actor                       = *(void **) node;
            *(s32 *) ((u8 *) actor + 4) = *(s32 *) ((u8 *) actor + 4) & ~0x02000000;
            node                        = *(void **) ((u8 *) node + 4);
        } while (node != NULL);
    }
    Text_RestoreLayer();
    Text_RestoreFont();
    Screen_PopCurrent();
    *(volatile u16 *) REG_WININ_SUB  = bytes->unk_D80;
    *(volatile u16 *) REG_WINOUT_SUB = bytes->unk_D82;
    hero                             = (s32) gWorld->player;
    if (hero != 0) {
        State_SetInputLock(hero, 0, 0);
    }
    if ((u8) bytes->unk_18 != 0) {
        bytes->popupState = 5;
    }
}
