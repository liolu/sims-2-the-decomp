/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 data_0211f030;
extern s32 gGame;
extern GameWorld *gWorld;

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
void Game_OpenMenu();

/* Script command 0x17: opens conversation p0 (menu 14) with p1 and p2; ids 3, 0x23 and 0xA6 open a note instead
 * (menu 33). */
void Script_OpOpenConversation(void *unused0, u8 *params) {
    Msg m;
    u8 conversationId;

    conversationId = params[0];
    if ((conversationId == 3) || (conversationId == 0x23) || (conversationId == 0xA6)) {
        Game_OpenMenu(gGame, 0x21, 1, *(u16 *) (*(u8 **) ((u8 *) &data_0211f030 + (conversationId * 8))), (s32) gWorld->player,
                      params[1] | (params[2] << 8));
        return;
    }
    m.s.f0   = 0;
    m.s.c    = 0x3F;
    m.s.w    = 0x58;
    m.s.f1   = 1;
    m.s.type = conversationId;
    m.s.f2   = 0;
    m.s.a    = params[1];
    m.s.b    = params[2];
    Game_OpenMenu(gGame, 0xE, 1, (s32) gWorld->player, m.w[0], m.w[1]);
}
