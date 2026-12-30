/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameWorld *gWorld;
extern CPopupManager *gGame;
extern u8 *gState;
void CNPCControllerParams_Ctor(u8 *p);
void Actor_AddController(s32 a, s32 b, u8 *c, s32 d);
void Screen_PushCurrent(s32 p);
void CScene_PlayMusic(s32 p);
void CHudDisplay_ShowNotification(s32 a, s32 b, s32 c);
void Screen_PopCurrent(void);
void ControllerParams_Dtor(u8 *p);

/* Completes the type 3 (aliens) quests of the current room when no alien is left: frees the NPC, text 0x965 or
 * 0x966, reward of 300. */
void Npc_CompleteAlienQuest(NpcList *npcList) {
    u8 params[0x20];
    u8 i;
    s32 banner;
    u8 *state;
    s32 npcActor;
    s32 v;
    s32 hud;
    u8 *quest;
    u8 *moneyPtr;
    u8 *q;

    for (i = 0; i < 10; i++) {
        quest = (u8 *) npcList + i * 0x4c;
        if (quest[0xa41] == 0) {
            continue;
        }
        if (*(u16 *) (quest + 0xa3e) != gWorld->roomId) {
            continue;
        }
        if (*(s32 *) (quest + 0xa44) != 3) {
            continue;
        }
        if (*(u16 *) (quest + 0xa48) != 0) {
            continue;
        }
        quest[0xa41]         = 0;
        npcList->questsDirty = 1;
        npcActor             = *(s32 *) ((u8 *) npcList + *(u16 *) (quest + 0xa3c) * 0x2c + 0x24);
        CNPCControllerParams_Ctor(params);
        if (npcActor != 0) {
            Actor_AddController(npcActor, 5, params, 0);
        }
        hud = (s32) gGame->menuTop;
        Screen_PushCurrent(0);
        banner = hud + 0x24;
        CScene_PlayMusic((s32) gWorld->scene);
        v = *(s32 *) (quest + 0xa38);
        if (v == 0x862) {
            CHudDisplay_ShowNotification(banner, 0x966, 0x973);
            state    = gState;
            moneyPtr = state + 0x2f60;
            state += 0x2000;
            *(s32 *) (state + 0xf60) += 0x12c;
            v = *(s32 *) (state + 0xf60);
            if (v > 0xf423f) {
                *(s32 *) moneyPtr = 0xf423f;
            } else if (v < 0) {
                *(s32 *) moneyPtr = 0;
            }
            moneyPtr[0xc] = 1;
            *(s32 *) (moneyPtr + 4) += 0x12c;
            v = *(s32 *) (moneyPtr + 4);
            if (v > 0xf423f || v < 0) {
                *(s32 *) (moneyPtr + 4) = 0xf423f;
            }
        } else if (v != 0x851) {
            CHudDisplay_ShowNotification(banner, 0x965, 0x973);
            state    = gState;
            moneyPtr = state + 0x2f60;
            state += 0x2000;
            *(s32 *) (state + 0xf60) += 0x12c;
            v = *(s32 *) (state + 0xf60);
            if (v > 0xf423f) {
                *(s32 *) moneyPtr = 0xf423f;
            } else if (v < 0) {
                *(s32 *) moneyPtr = 0;
            }
            moneyPtr[0xc] = 1;
            *(s32 *) (moneyPtr + 4) += 0x12c;
            v = *(s32 *) (moneyPtr + 4);
            if (v > 0xf423f || v < 0) {
                *(s32 *) (moneyPtr + 4) = 0xf423f;
            }
        }
        Screen_PopCurrent();
        ControllerParams_Dtor(params);
    }
}
