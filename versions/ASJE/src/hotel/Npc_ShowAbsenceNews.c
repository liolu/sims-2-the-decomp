/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 a;
    u8 b;
    u8 c;
} W4;

typedef struct {
    u16 a;
    u8 b;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 rest : 5;
} W4B;

void Game_OpenMenu();
s32 Fade_IsAnyActive();
void Text_SetStringParam();
s32 Text_GetString();
void NpcTask_AddAlienVisitors();
s32 Hotel_IsRoomBuilt();
void Player_SavePosition();
void Music_StopAll();
extern CPopupManager *gGame;
extern GameState *gState;
extern GameWorld *gWorld;

/* Shows the absence news (+0xD0C) one by one as conversations; for a clock cheater (0x9EF), starts the video and
 * an alien invasion of nine rooms. */
void Npc_ShowAbsenceNews(u8 *npcs) {
    s32 keepEntry;
    u8 i;
    s32 hasTask;
    s32 off;
    s32 k12;
    u16 *news;
    u16 textId;
    W4 message;
    W4B options;
    u8 *menu;
    s32 menuId;

    menu   = (u8 *) gGame->menuBottom;
    menuId = menu != 0 ? *(s32 *) (menu + 4) : 0x32;
    if (menuId != 0xC) {
        return;
    }
    if (*(s32 *) gGame->requestBottom != 0x32) {
        return;
    }
    i         = 0;
    keepEntry = 0;
    k12       = 12;
    do {
        off    = i * k12;
        textId = *(u16 *) (npcs + off + 0xD00 + 0xC);
        if (textId != 0) {
            news = (u16 *) (npcs + 0xD0C + off);
            if (textId == 0x9EF && *(s32 *) (npcs + off + 0xD10) == 1) {
                if (Fade_IsAnyActive() == 0) {
                    Player_SavePosition(gState->player, (s32) gWorld->player);
                    gState->savedRoom = (s8) * (s32 *) &gWorld->roomId;
                    Music_StopAll();
                    menu   = (u8 *) gGame->menuTop;
                    menuId = menu != 0 ? *(s32 *) (menu + 4) : 0x32;
                    Game_OpenMenu(gGame, 0x26, 0, menuId, 0xC, 0);
                    Game_OpenMenu(gGame, 0x2B, 1, 0, 0x32, 0);
                    off     = 0;
                    hasTask = 0x851;
                    do {
                        if (*(u8 *) (npcs + off * 0x4C + 0xA41) != 0 && *(s32 *) (npcs + off * 0x4C + 0xA38) == hasTask) {
                            hasTask = 1;
                            goto fnd;
                        }
                        off = (u8) (off + 1);
                    } while ((u32) off < 10);
                    hasTask = 0;
                fnd:
                    if (hasTask == 0) {
                        if (Hotel_IsRoomBuilt(gState->hotel, 2) != 0) {
                            NpcTask_AddAlienVisitors(2);
                        }
                        if (Hotel_IsRoomBuilt(gState->hotel, 3) != 0) {
                            NpcTask_AddAlienVisitors(3);
                        }
                        if (Hotel_IsRoomBuilt(gState->hotel, 5) != 0) {
                            NpcTask_AddAlienVisitors(5);
                        }
                        if (Hotel_IsRoomBuilt(gState->hotel, 6) != 0) {
                            NpcTask_AddAlienVisitors(6);
                        }
                        if (Hotel_IsRoomBuilt(gState->hotel, 9) != 0) {
                            NpcTask_AddAlienVisitors(9);
                        }
                        if (Hotel_IsRoomBuilt(gState->hotel, 0xD) != 0) {
                            NpcTask_AddAlienVisitors(0xD);
                        }
                        if (Hotel_IsRoomBuilt(gState->hotel, 0x11) != 0) {
                            NpcTask_AddAlienVisitors(0x11);
                        }
                        if (Hotel_IsRoomBuilt(gState->hotel, 0x13) != 0) {
                            NpcTask_AddAlienVisitors(0x13);
                        }
                        if (Hotel_IsRoomBuilt(gState->hotel, 0x18) != 0) {
                            NpcTask_AddAlienVisitors(0x18);
                        }
                    }
                } else {
                    keepEntry = 1;
                }
            } else {
                Text_SetStringParam(Text_GetString(*(s32 *) (npcs + 0xD10 + i * k12) + 0x143), 1);
                Text_SetStringParam(Text_GetString(*(u8 *) (npcs + 0xD14 + i * k12) + 0x80), 2);
                options.b  = 0x2D;
                options.a  = 0x58;
                options.f0 = 1;
                options.f1 = 0;
                options.f2 = 1;
                message.a  = *news;
                message.b  = 0;
                message.c  = 0;
                Game_OpenMenu(gGame, 0xE, 1, (s32) gWorld->player, *(s32 *) &message, *(s32 *) &options);
            }
            if (keepEntry == 0) {
                *news = 0;
            }
            return;
        }
        i = i + 1;
    } while (i < 10);
}
