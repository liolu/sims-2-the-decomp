/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK CActorScriptVarMonitor_SetConversation(s32, s32, s32);
s32 CActorScriptVarMonitor_Ctor(s32, s32, s32, s32);
s32 Mem_New(s32, s32, s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
s32 State_CanStartConversation(s32);

extern u8 data_0211ec98;
extern u8 gGame;
extern u8 gState;
extern GameWorld *gWorld;

/* Script command 0x2A: opens conversation p0 (menu 14) with p1, p2, or waits through a monitor until the game is
 * ready; p0 = 3 opens a note. */
void Script_OpQueueConversation(s32 unused, u8 *params) {
    u8 message[8];
    u32 conversationId;
    u32 firstParam;
    u32 secondParam;
    u32 flags;
    s32 monitor;

    conversationId = params[0];
    if (conversationId == 3) {
        Game_OpenMenu(*(s32 *) &gGame, 0x21, 1, *(u16 *) (*(u8 **) ((u8 *) &data_0211ec98 + conversationId * 8)),
                      (s32) gWorld->player, params[1] | (params[2] << 8));
        return;
    }
    *(u16 *) message       = conversationId;
    firstParam             = params[1];
    message[2]             = firstParam;
    secondParam            = params[2];
    message[7]             = (message[7] & ~1) | 1;
    message[7]             = message[7] | 2;
    message[3]             = secondParam;
    message[6]             = 0x3f;
    *(u16 *) (message + 4) = 0x58;
    message[7]             = message[7] & ~4;
    if (State_CanStartConversation(*(s32 *) &gState) != 0) {
        Game_OpenMenu(*(s32 *) &gGame, 0xe, 1, (s32) gWorld->player, *(volatile s32 *) message,
                      *(volatile s32 *) (message + 4));
        return;
    }
    monitor = Mem_New(0x20, 0, 4);
    if (monitor != 0) {
        monitor = CActorScriptVarMonitor_Ctor(monitor, 0, 0, 1);
    }
    CActorScriptVarMonitor_SetConversation(monitor, *(volatile s32 *) message, *(volatile s32 *) (message + 4));
}
