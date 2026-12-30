/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 gGame;
extern u8 gState;
extern GameWorld *gWorld;
extern u8 data_ov010_02152a00;
extern u8 gScreen;
extern u8 gActorLists;

void CScene_PlayMusic(void *a);
void Mem_Free(void *a);
void State_SetInputLock(void *a, s32 b, s32 c);
void Palette_ResetEffects(void);
void Bg_ResetAllLayers(void);
void ActorList_DestroyAll(void *a);

/* Closes Moogoo Monkey: adds the winnings +0x1F2 to money (State+0x2F68, 999999 max) if the main screen is menu 2,
 * frees the draw pile and gives back the controls. */
void CMooGooMonkey_Stop(CMooGooMonkey *self) {
    s32 *moneyStats;
    s32 winnings;
    u8 *t;
    s32 menuId;

    t      = *(u8 **) &gGame;
    t      = *(u8 **) (t + 0xda8);
    menuId = (t != 0) ? *(s32 *) (t + 4) : 0x32;
    if (menuId == 2) {
        moneyStats = (s32 *) (*(u8 **) &gState + 0x2f68);
        winnings   = self->winnings;
        moneyStats[0] += winnings;
        if (moneyStats[0] > 0xf423f) {
            moneyStats[0] = 0xf423f;
        } else if (moneyStats[0] < 0) {
            moneyStats[0] = 0;
        }
        if (winnings > 0) {
            ((u8 *) moneyStats)[0xc] = 1;
            moneyStats[1] += winnings;
            if (moneyStats[1] > 0xf423f || moneyStats[1] < 0) {
                moneyStats[1] = 0xf423f;
            }
        } else {
            moneyStats[2] -= winnings;
            if (moneyStats[2] > 0xf423f || moneyStats[2] < 0) {
                moneyStats[2] = 0xf423f;
            }
        }
    }
    t      = *(u8 **) &gGame;
    t      = *(u8 **) (t + 0xda8);
    menuId = (t != 0) ? *(s32 *) (t + 4) : 0x32;
    if (menuId == 2) {
        CScene_PlayMusic(gWorld->scene);
    }
    if (self->deck != 0) {
        Mem_Free(self->deck);
        self->deck = 0;
    }
    if (data_ov010_02152a00 == 0) {
        State_SetInputLock(gWorld->player, 0, 0);
    }
    Palette_ResetEffects();
    Bg_ResetAllLayers();
    ActorList_DestroyAll((u8 *) &gActorLists + *(s32 *) &gScreen * 0x34);
}
