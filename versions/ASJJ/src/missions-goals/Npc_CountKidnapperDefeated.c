/* compiler: 1.2/sp2p3 */
#include "classes.h"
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

void *CNPCControllerParams_Ctor(void *);
void Actor_PlayAnim(u8 *, s32, s32, s32, s32);
void Actor_AddController(u8 *, s32, void *, s32);
void ControllerParams_Dtor(void *);
void Screen_PushCurrent(s32);
void CHudDisplay_ShowNotification(u8 *, s32, s32);
void CInteractableNPC_BuildActions(u8 *, u8 *);
void Actor_FaceActor(u8 *, u8 *, s32);
void Game_OpenMenu(u8 *, s32, s32, s32, s32, s32);
void Screen_PopCurrent(void);
extern s32 gScreen;
extern s32 gFriendshipThresholds[];
extern GameWorld *gWorld;
extern CPopupManager *gGame;
extern u8 *gState;

static inline void Toggle(void) {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

static inline void SetState(u8 *e, u8 state) {
    u8 *obj;
    u8 *q;

    e[0x1A] = state;
    obj     = *(u8 **) (e + 0x24);
    if (obj == 0) {
        return;
    }
    q = *(u8 **) (obj + 0x130);
    if (q == 0) {
        return;
    }
    *(s32 *) (q + 8)   = 0;
    *(s32 *) (q + 0xC) = 0;
    CInteractableNPC_BuildActions(*(u8 **) (obj + 0x130), obj);
}

static inline void AddLevel(u8 *e, s32 n) {
    s32 v;
    u8 *p;

    v = *(s8 *) (e + 0x1C) + n;
    if (*(s32 *) (gState + 0x70) == 2) {
        v += 1;
    }
    if (v < -0x64) {
        v = -0x64;
    } else if (v > 0x64) {
        v = 0x64;
    }
    *(s8 *) (e + 0x1C) = (s8) v;
    p                  = e + 0x1B;
    *p                 = 0;
    while (e[0x1B] < 6 && *(s8 *) (e + 0x1C) > gFriendshipThresholds[e[0x1B]]) {
        *p = *p + 1;
    }
}

/* Removes one kidnapper from the type 4 quest of the room; on the last one, frees the friend (text 0x967),
 * friendship +5 and thanks 0x932. */
void Npc_CountKidnapperDefeated(NpcList *npcList) {
    u8 params[0x1C];
    W4 message;
    W4B sender;
    u8 i;
    u8 *npcActor;
    u8 *quest;
    u8 *hud;

    i = 0;
    do {
        quest = (u8 *) npcList + i * 0x4C;
        if (quest[0xA41] != 0 && *(s32 *) (quest + 0xA44) == 4 && *(u16 *) (quest + 0xA3E) == gWorld->roomId) {
            if (*(u16 *) (quest + 0xA48) != 0) {
                *(u16 *) (quest + 0xA48) = (u16) (*(u16 *) (quest + 0xA48) - 1);
                if (*(u16 *) (quest + 0xA48) == 0) {
                    quest[0xA41]         = 0;
                    npcList->questsDirty = 1;
                    Toggle();
                    npcActor = *(u8 **) ((u8 *) npcList + *(u16 *) (quest + 0xA3C) * 0x2C + 0x24);
                    if (npcActor != 0) {
                        CNPCControllerParams_Ctor(params);
                        Actor_PlayAnim(npcActor, 0, 0, 1, 0);
                        Actor_AddController(npcActor, 5, params, 0);
                        hud                  = *(u8 **) (npcActor + 0x130);
                        *(s32 *) (hud + 8)   = 0;
                        *(s32 *) (hud + 0xC) = 0;
                        CInteractableNPC_BuildActions(*(u8 **) (npcActor + 0x130), npcActor);
                        ControllerParams_Dtor(params);
                    }
                    Toggle();
                    hud = (u8 *) gGame->menuTop;
                    Screen_PushCurrent(0);
                    CHudDisplay_ShowNotification(hud + 0x24, 0x967, 0x973);
                    SetState((u8 *) npcList + *(u16 *) (quest + 0xA3C) * 0x2C, 5);
                    AddLevel((u8 *) npcList + *(u16 *) (quest + 0xA3C) * 0x2C, 5);
                    Actor_FaceActor(*(u8 **) (((u8 *) gWorld) + 0xF8), npcActor, 0);
                    sender.b  = *(u16 *) (quest + 0xA3C);
                    sender.f0 = 0;
                    sender.a  = 0x58;
                    sender.f1 = 0;
                    sender.f2 = 1;
                    message.a = 0x932;
                    message.b = 0;
                    message.c = 0;
                    Game_OpenMenu(((u8 *) gGame), 0xE, 1, *(s32 *) (((u8 *) gWorld) + 0xF8), *(s32 *) &message,
                                  *(s32 *) &sender);
                    Screen_PopCurrent();
                }
            }
        }
        i++;
    } while (i < 10);
}
