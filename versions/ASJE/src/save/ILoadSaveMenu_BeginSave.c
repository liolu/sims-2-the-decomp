/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 b[16];
} B16;
typedef struct {
    u8 a;
    u8 b;
} B2;

M2C_UNK Save_ClearBuffer();
M2C_UNK Game_ShowPopup(void *, s32, s32, s32, s32, s32);
M2C_UNK State_Save(s32);
extern CPopupManager *gGame;
extern u8 gLoadSave[];
extern u8 gSaveSlots[];
extern u8 gSaveSlotsEnd[];
extern s32 gState;
extern s32 data_027e0004;
extern s8 data_ov008_0214b0c0;
extern s8 data_ov008_0214b0c4;
extern s32 data_ov008_0214b0cc;

/* Starts saving into the slot at +0x70: shows message 0x97B, backs up the slot header (0x30 bytes) and writes the
 * game state into the buffer. */
void ILoadSaveMenu_BeginSave(ILoadSaveMenu *self) {
    volatile s32 unused[2];
    u8 *callbackObj;
    u8 *slotHeader;
    s32 currentSlot;

    callbackObj = ((u8 *) self);
    if (self != NULL) {
        callbackObj = (u8 *) self + 0x24;
    }
    gGame->popupCallback = callbackObj;
    Game_ShowPopup(gGame, 0x97B, 0x97A, 3, 1, 1);
    data_027e0004 |= 0x200000;
    currentSlot                   = *(s32 *) (gLoadSave + 0xA4);
    data_ov008_0214b0c0           = (currentSlot != self->selectedSlot);
    data_ov008_0214b0c4           = (currentSlot == -1);
    self->previousSlotUsed        = gSaveSlotsEnd[self->selectedSlot];
    slotHeader                    = gSaveSlots + self->selectedSlot * 0x30;
    self->backupSaveId            = *(s32 *) slotHeader;
    unused[0]                     = *(s32 *) (slotHeader + 4);
    self->backupMusicVolume       = *(s32 *) (slotHeader + 4);
    unused[1]                     = *(s32 *) (slotHeader + 8);
    self->backupSfxVolume         = *(s32 *) (slotHeader + 8);
    self->backupConceptArt        = *(u16 *) (slotHeader + 0xC);
    self->unk_46                  = *(u8 *) (slotHeader + 0xE);
    self->unk_47                  = *(u8 *) (slotHeader + 0xF);
    self->backupCreateDate        = *(s32 *) (slotHeader + 0x10);
    self->backupSaveDate          = *(s32 *) (slotHeader + 0x14);
    self->backupMoney             = *(s32 *) (slotHeader + 0x18);
    *(B16 *) ((u8 *) self + 0x54) = *(B16 *) (slotHeader + 0x1C);
    self->backupRoom              = *(u8 *) (slotHeader + 0x2C);
    *(B2 *) ((u8 *) self + 0x65)  = *(B2 *) (slotHeader + 0x2D);
    self->unk_67                  = *(u8 *) (slotHeader + 0x2F);
    self->previousSlot            = *(s32 *) (gLoadSave + 0xA4);
    Save_ClearBuffer();
    *(s32 *) (gLoadSave + 0xA4) = self->selectedSlot;
    data_ov008_0214b0cc         = 0;
    State_Save(gState);
    gSaveSlotsEnd[self->selectedSlot] = 1;
}
