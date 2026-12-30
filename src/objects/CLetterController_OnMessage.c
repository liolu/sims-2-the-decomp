/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Actor_PlayAnim(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);
s32 CLetterController_StartReading(M2C_UNK, s32);
M2C_UNK Game_OpenMenu(s32, M2C_UNK, M2C_UNK, s32, s32, s32);
extern s32 gGame;

/* 10: the Sim (sim) reads the letter; 0x36: opens CNoteMenu (33) with text 0x4A8; 0x20: puts the Sim back to
 * animation 0. */
s32 CLetterController_OnMessage(M2C_UNK controller, s32 message, s32 sim) {
    switch (message) {                                 /* irregular */
        case 0xA:
            return CLetterController_StartReading(controller, sim);
        case 0x36:
            Game_OpenMenu(gGame, 0x21, 1, 0x4A8, sim, 0);
            return 2;
        case 0x20:
            Actor_PlayAnim(sim, 0, 1, 1, 0);
            return 2;
        default:
            return 0;
    }
}
