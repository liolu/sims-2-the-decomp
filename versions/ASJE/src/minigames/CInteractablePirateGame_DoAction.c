/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern s32 gGame;
extern GameWorld *gWorld;
extern GameState *gState;

typedef struct {
    u16 type;
    u8 a;
    u8 b;
    u16 w;
    u8 c;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 rest : 5;
} MsgS;
typedef union {
    MsgS s;
    s32 w[2];
} Msg;

void Player_SavePosition(u8 *, s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);

/* Keelhaulin' cards: 0x62 opens menu 0x10 CPirateCards in mode 0, "Hotseat" (0x49) in mode 2, 0x5D shows the rules
 * (text 0xBB). */
s32 CInteractablePirateGame_DoAction(u8 *self, s32 action) {
    Msg popupMsg;
    u8 actionId;

    Player_SavePosition(gState->player, (s32) gWorld->player);
    actionId = self[action + 0x10];
    if (actionId == 0x62) {
        Game_OpenMenu(gGame, 0, 0, 0, 0, 0);
        Game_OpenMenu(gGame, 0x10, 1, 0, 0, 0);
    } else if (actionId == 0x5d) {
        popupMsg.s.f0   = 0;
        popupMsg.s.f1   = 0;
        popupMsg.s.c    = 0x2b;
        popupMsg.s.w    = 0x58;
        popupMsg.s.f2   = 0;
        popupMsg.s.type = 0xbb;
        popupMsg.s.a    = 0;
        popupMsg.s.b    = 0;
        Game_OpenMenu(gGame, 0xe, 1, (s32) gWorld->player, popupMsg.w[0], popupMsg.w[1]);
    } else {
        Game_OpenMenu(gGame, 0, 0, 0, 0, 0);
        Game_OpenMenu(gGame, 0x10, 1, 2, 0, 0);
    }
    return 6;
}
