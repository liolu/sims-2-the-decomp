/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 unk_000[0xe34];
    s32 unk_e34;
} Obj;

extern s32 gMenuOverlays[];
extern s32 data_027e0004;
extern u32 data_021397ec;
void FS_UnloadOverlay(s32);
void FS_LoadOverlay(s32);
void MIi_LockCard(void);
u32 CARDi_ReadRomID(void);
void MIi_UnlockCard(void);
void Card_ShowRemovedScreen(void);

/* Loads the code overlay of menu menuId (gMenuOverlays table, -1 = none) after unloading the previous one
 * (+0xE34); stops if the card was removed. */
void Game_LoadMenuOverlay(Obj *game, s32 menuId) {
    s32 overlayId = gMenuOverlays[menuId];
    u32 cardId;

    if (game->unk_e34 != overlayId && game->unk_e34 != -1) {
        FS_UnloadOverlay(0);
    }
    game->unk_e34 = overlayId;
    if (game->unk_e34 == -1) {
        return;
    }
    FS_LoadOverlay(0);
    if (!(data_027e0004 & 0x40000000)) {
        return;
    }
    MIi_LockCard();
    cardId = CARDi_ReadRomID();
    MIi_UnlockCard();
    if (cardId == data_021397ec) {
        return;
    }
    Card_ShowRemovedScreen();
    while (1) {
    }
}
