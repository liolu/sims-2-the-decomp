/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Actor_PlayAnim(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
s32 CDresserController_StartUse(void *, M2C_UNK);
M2C_UNK Game_OpenMenu(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK Player_SavePosition(s32, M2C_UNK);
extern s32 gGame;
extern GameState *gState;
extern GameWorld *gWorld;

/* 10: uses the dresser; 0x20: plays the animation anim; 0x32: for dressers 0x96 to 0x9F, opens Create-a-Sim (menus
 * 9 and 10, page 7). */
s32 CDresserController_OnMessage(CDresserController *self, s32 message, M2C_UNK anim) {
    u16 dresserId;

    switch (message) {                                 /* irregular */
        case 10:
            return CDresserController_StartUse(self, anim);
        case 32:
            Actor_PlayAnim(self->actor, anim, 0, 1, 0);
            return 0;
        case 50:
            dresserId = self->actor->id;
            if (((u32) dresserId >= 0x96U) && ((u32) dresserId <= 0x9FU)) {
                Player_SavePosition(((s32) gState) + 0x18, anim);
                Game_OpenMenu(gGame, 9, 0, 0, 0, 0);
                Game_OpenMenu(gGame, 0xA, 1, 7, gWorld->roomId, 0);
            }
            return 0;
        default:
            return 0;
    }
}
