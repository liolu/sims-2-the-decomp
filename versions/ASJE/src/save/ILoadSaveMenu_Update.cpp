/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 b[16];
} B16;
typedef struct {
    u8 b[2];
} B2;

extern "C" {
void Game_OpenMenu(void *, s32, s32, s32, s32, s32);
void Game_ShowPopup(void *, s32, s32, s32, s32, s32);
void State_Load(s32);
s32 Sound_Play(s32);
void ILoadSaveMenu_BeginSave(u8 *);
extern u8 *gPad;
extern u8 *gGame;
typedef struct {
    u8 b[0x30];
} Entry;
typedef struct {
    Entry *cur;
    s32 x4;
    Entry e[3];
    u8 used[4];
    s32 curIdx;
    s32 xa0;
    s32 sel;
} Save;
extern Save gLoadSave;
extern s32 gState;
extern s32 data_027e0004;
extern u8 data_ov008_0214b0c8;
}

struct V {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(s32 i);
};

/* Handles the three slots and the popup answer: starts the game, goes back, confirms overwriting, or shows errors
 * 0x97D and 0x97E. */
extern "C" void ILoadSaveMenu_Update(u8 *self) {
    volatile s32 tmp[2];
    u8 *slotHeader;
    u8 *button;
    s32 messageId;
    s32 i;
    u8 pressed;

    i                                 = 0;
    pressed                           = ((CPopupManager *) gGame)->unk_19;
    ((CPopupManager *) gGame)->unk_19 = 0;
    if (pressed != 0) {
        data_027e0004 &= ~0x200000;
        if (data_ov008_0214b0c8 != 0) {
            messageId = 0x97D;
            if (((CPopupManager *) gGame)->popupId == 1) {
                gLoadSave.used[gLoadSave.sel] = ((ILoadSaveMenu *) self)->previousSlotUsed;
                messageId                     = 0x97E;
                slotHeader                    = gLoadSave.e[gLoadSave.sel].b;
                *(s32 *) slotHeader           = ((ILoadSaveMenu *) self)->backupSaveId;
                tmp[0]                        = ((ILoadSaveMenu *) self)->backupMusicVolume;
                *(s32 *) (slotHeader + 4)     = ((ILoadSaveMenu *) self)->backupMusicVolume;
                tmp[1]                        = ((ILoadSaveMenu *) self)->backupSfxVolume;
                *(s32 *) (slotHeader + 8)     = ((ILoadSaveMenu *) self)->backupSfxVolume;
                *(u16 *) (slotHeader + 0xC)   = ((ILoadSaveMenu *) self)->backupConceptArt;
                *(u8 *) (slotHeader + 0xE)    = ((ILoadSaveMenu *) self)->unk_46;
                *(u8 *) (slotHeader + 0xF)    = ((ILoadSaveMenu *) self)->unk_47;
                *(s32 *) (slotHeader + 0x10)  = ((ILoadSaveMenu *) self)->backupCreateDate;
                *(s32 *) (slotHeader + 0x14)  = ((ILoadSaveMenu *) self)->backupSaveDate;
                *(s32 *) (slotHeader + 0x18)  = ((ILoadSaveMenu *) self)->backupMoney;
                *(B16 *) (slotHeader + 0x1C)  = *(B16 *) (self + 0x54);
                *(u8 *) (slotHeader + 0x2C)   = ((ILoadSaveMenu *) self)->backupRoom;
                *(B2 *) (slotHeader + 0x2D)   = *(B2 *) (self + 0x65);
                *(u8 *) (slotHeader + 0x2F)   = ((ILoadSaveMenu *) self)->unk_67;
                gLoadSave.sel                 = ((ILoadSaveMenu *) self)->previousSlot;
            }
            data_ov008_0214b0c8 = 0;
            Game_ShowPopup(gGame, messageId, 0x97C, 0, 3, 1);
            return;
        }
        switch (((CPopupManager *) gGame)->popupId) {
            case 0:
                State_Load(gState);
                return;
            case 1:
                Game_OpenMenu(gGame, 0xC, 1, 0, 0, 0);
                return;
            case 2:
                if (((CPopupManager *) gGame)->popupResult != 1) {
                    return;
                }
                ILoadSaveMenu_BeginSave(self);
                return;
        }
        return;
    }
    if ((*(u16 *) (gPad + 6) & 2) ||
        (button = ((ILoadSaveMenu *) self)->exitButton, pressed = button[0x8C], button[0x8C] = 0, pressed != 0)) {
        Sound_Play(0x160);
        if (((ILoadSaveMenu *) self)->menuId == 0x1A) {
            Game_OpenMenu(gGame, 0xC, 1, 0, 0, 0);
            return;
        }
        Game_OpenMenu(gGame, 0x18, 0, 0, 0, 0);
        Game_OpenMenu(gGame, 0, 1, 0, 0, 0);
        return;
    }
    for (i = 0; i < 3; i++) {
        button = ((u8 **) (self + 0x28))[i];
        if ((*(s32 *) (button + 4) & 1) == 1) {
            pressed      = button[0x8C];
            button[0x8C] = 0;
            if (pressed != 0) {
                Sound_Play(0x159);
                ((ILoadSaveMenu *) self)->selectedSlot = i;
                ((V *) self)->v5(i);
            }
        }
    }
}
