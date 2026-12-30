/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

u32 CActorHero_GetTemporaryTan(s32);
u32 CActorHero_GetSkinTone(s32);
M2C_UNK CActorHero_SetTemporaryTan(s32, u16, M2C_UNK);
M2C_UNK Actor_PlayAnim(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
s32 CModBedController_StartUse(void *, M2C_UNK);
M2C_UNK Game_OpenMenu(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK Player_SavePosition(void *, M2C_UNK);
extern s32 gGame;
extern GameState *gState;
extern GameWorld *gWorld;

/* 0x32: the Mod Bed 0xB3 opens Create-a-Sim (page 5); the tanning bed 0xB6 darkens the tan by one step
 * (State+0x47C0, maximum 3) and records the time at +0x47C4. */
s32 CModBedController_OnMessage(CModBedController *self, s32 message, M2C_UNK sim) {
    u16 newTan;
    u32 tanLevel;

    switch (message) {                                 /* irregular */
        case 10:
            return CModBedController_StartUse(self, sim);
        case 32:
            Actor_PlayAnim(self->actor, sim, 0, 1, 0);
            return 0;
        case 50:
            if (self->actor->id == 0xB3) {
                Player_SavePosition(gState->player, sim);
                Game_OpenMenu(gGame, 9, 0, 0, 0, 0);
                Game_OpenMenu(gGame, 0xA, 1, 5, gWorld->roomId, 0);
            } else {
                tanLevel = CActorHero_GetSkinTone((s32) gWorld->player);
                if (CActorHero_GetTemporaryTan((s32) gWorld->player) <= 3U) {
                    tanLevel = CActorHero_GetTemporaryTan((s32) gWorld->player);
                }
                if (tanLevel < 3U) {
                    newTan           = tanLevel + 1;
                    gState->unk_47C0 = newTan;
                    CActorHero_SetTemporaryTan((s32) gWorld->player, newTan, 1);
                }
                gState->unk_47C4 = gState->now;
            }
            return 0;
        default:
            return 0;
    }
}
