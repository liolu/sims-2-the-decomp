/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern CPopupManager *gGame;
extern u8 gState;
extern GameWorld *gWorld;

void CScene_PlayMusic(s32);
void Screen_PushCurrent(s32);
void CHudDisplay_ShowNotification(s32, s32, s32);
void Screen_PopCurrent(void);

/* Removes one enemy from the attack (type 7) of gang gangId in the current room; on the last one, reward of 450
 * and text 0x965 (aliens, gangId = 0x20) or 0x971. */
void Npc_CountGoonDefeated(NpcList *npcList, s32 gangId) {
    u8 i = 0;
    do {
        u8 *quest = (u8 *) npcList + i * 0x4C;
        if (quest[0xA41] != 0 && *(s32 *) (quest + 0xA44) == 7 && gangId == *(u16 *) (quest + 0xA3C) &&
            *(u16 *) (quest + 0xA3E) == gWorld->roomId) {
            if (*(u16 *) (quest + 0xA48) != 0) {
                *(u16 *) (quest + 0xA48) = (u16) (*(u16 *) (quest + 0xA48) - 1);
                if (*(u16 *) (quest + 0xA48) == 0) {
                    CScene_PlayMusic((s32) gWorld->scene);
                    quest[0xA41]         = 0;
                    npcList->questsDirty = 1;
                    {
                        s32 hud = (s32) gGame->menuTop;
                        s32 banner;
                        Screen_PushCurrent(0);
                        banner = hud + 0x24;
                        if (gangId == 0x20) {
                            CHudDisplay_ShowNotification(banner, 0x965, 0x973);
                        } else {
                            CHudDisplay_ShowNotification(banner, 0x971, 0x973);
                        }
                    }
                    {
                        u8 *g                         = *(u8 **) &gState;
                        u8 *p                         = g + 0x2f68;
                        *(s32 *) (g + 0x2000 + 0xf68) = *(s32 *) (g + 0x2000 + 0xf68) + 0x1C2;
                        if (*(s32 *) (g + 0x2000 + 0xf68) > 0xF423F) {
                            *(s32 *) p = 0xF423F;
                        } else if (*(s32 *) (g + 0x2000 + 0xf68) < 0) {
                            *(s32 *) p = 0;
                        }
                        *(u8 *) (p + 0xC) = 1;
                        *(s32 *) (p + 4)  = *(s32 *) (p + 4) + 0x1C2;
                        if (*(s32 *) (p + 4) > 0xF423F || *(s32 *) (p + 4) < 0) {
                            *(s32 *) (p + 4) = 0xF423F;
                        }
                    }
                    Screen_PopCurrent();
                }
            }
        }
        i++;
    } while (i < 10);
}
