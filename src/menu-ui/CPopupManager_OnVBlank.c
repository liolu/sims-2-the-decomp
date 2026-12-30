/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

void Screen_PopCurrent(void);
void Screen_PushCurrent(s32);
void Bg_ShowLayer(s32);
void CPopupManager_CopyTilemap(void *);
void CPopupManager_RestoreScreen(void *);

typedef struct Func02058388Obj {
    u8 unk_00[8];
    s32 state;
    u8 unk_0c[0x1c - 0xc];
    s32 unk_1c;
    u8 unk_20[0x30 - 0x20];
    s32 unk_30;
    u8 unk_34[0x54c - 0x34];
    s32 unk_54c;
    u8 unk_550[0xd84 - 0x550];
    u16 unk_d84;
    u16 unk_d86;
    u8 unk_d88[0xda4 - 0xd88];
    u8 unk_da4;
} Func02058388Obj;

/* At each VBlank, applies the display windows and copies the map of the open message; in state 4, restores the
 * screen as it was before the message. */
void CPopupManager_OnVBlank(Func02058388Obj *self) {
    s32 popupState = self->state;
    if (popupState < 1) {
        return;
    }
    if (popupState == 5) {
        return;
    }
    if (popupState == 1 && self->unk_1c == 0) {
        return;
    }
    if (popupState == 4) {
        CPopupManager_RestoreScreen(self);
        return;
    }
    *(volatile u16 *) REG_WININ_SUB  = self->unk_d84;
    *(volatile u16 *) REG_WINOUT_SUB = self->unk_d86;
    if (self->unk_30 != 0) {
        self->unk_30--;
    }
    Screen_PushCurrent(1);
    CPopupManager_CopyTilemap(self);
    Bg_ShowLayer(0);
    if (self->unk_da4 != 0) {
        *(volatile u16 *) REG_BLDY_SUB = self->unk_54c;
    }
    Screen_PopCurrent();
}
