/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK Save_RewindBuffer();
M2C_UNK Game_ShowPopup(void *, s32, s32, M2C_UNK, s32, s32);
extern CPopupManager *gGame;
extern M2C_UNK gLoadSave;
extern s32 data_027e0004;
extern s32 data_ov008_0214ad2c;

/* Called when the player picks slot slot: shows the loading message (0x97B, 0x979) and prepares the card read. */
void CLoadMenu_OnSlotSelected(s32 self, s32 slot) {
    s32 target;

    target = self;
    if (target != 0) {
        target += 0x24;
    }
    M2C_FIELD(((void *) gGame), s32 *, 0x28) = target;
    Game_ShowPopup(gGame, 0x97B, 0x979, 3, 0, 1);
    data_027e0004 |= 0x200000;
    Save_RewindBuffer();
    M2C_FIELD(&gLoadSave, s32 *, 0xA4) = slot;
    data_ov008_0214ad2c                = 0;
}
