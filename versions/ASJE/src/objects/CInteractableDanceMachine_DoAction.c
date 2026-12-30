/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern s32 gScreen;
extern GameWorld *gWorld;
extern u16 data_02124634[];
extern s32 gGame;

void CGradualLookAtControllerParams_Ctor(void *p);
void CWaypointControllerParams_Ctor(void *p);
void CWaitForControllerParams_Ctor(void *p);
void CCoreStateControllerParams_Ctor(void *p);
void CSFXControllerParams_Ctor(void *p);
void CAnimationControllerParams_Ctor(void *p);
void Actor_PushController(void *obj, s32 kind, void *buf, s32 zero);
u32 Random_GetUpTo(u32 n);
void ControllerParams_Dtor(void *p);
void Game_ShowPopup(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 CControllerManager_IsControllerActive(void *p, s32 a, s32 b);
void CControllerManager_KillByType(void *p, s32 a, s32 b);

typedef struct {
    void *vt;
    u8 *p4;
    s32 n8;
    s32 nc;
    u8 arr[1];
} Ctx;

void IInteractable_SaveActions(Ctx *c);
void IInteractable_RestoreActions(Ctx *c);
void IInteractable_RefreshHud(Ctx *c);
s32 IInteractableMonthly_DoAction(Ctx *c, s32 i);

typedef struct {
    volatile s32 v1[3];
    volatile s32 v2[3];
    u8 bA[0x30];
    u8 bB[0x34];
    u8 bC[0x1c];
    u8 bD[0x28];
    u8 bE[0x3c];
    u8 bF[0x48];
} Fr;

/* Dance machine: 0x20 makes the player walk onto it and dance (animation 0xAC, sound picked from data_02124634);
 * 0x0C stops. Popup 0xA1A if busy. */
s32 CInteractableDanceMachine_DoAction(Ctx *interaction, s32 actionIndex) {
    Fr frame;
    u8 *player;
    s32 *posPtr;
    s32 posX, posY, posZ;
    s32 j;

    switch (interaction->arr[actionIndex]) {
        case 0x20:
            if (*(s32 *) (interaction->p4 + 0x134) == 0) {
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                gWorld->player->user               = interaction->p4;
                *(u8 **) (interaction->p4 + 0x134) = *(u8 **) (((u8 *) gWorld) + 0xf8);
                player                             = *(u8 **) (((u8 *) gWorld) + 0xf8);
                CGradualLookAtControllerParams_Ctor(frame.bA);
                CWaypointControllerParams_Ctor(frame.bB);
                CWaitForControllerParams_Ctor(frame.bF);
                CCoreStateControllerParams_Ctor(frame.bC);
                CSFXControllerParams_Ctor(frame.bD);
                CAnimationControllerParams_Ctor(frame.bE);
                *(s32 *) (frame.bC + 0x10) = 0;
                Actor_PushController(player, 0x26, frame.bC, 0);
                *(u16 *) (frame.bD + 0x10) = 0x2b;
                Actor_PushController(player, 0x2d, frame.bD, 0);
                *(u16 *) (frame.bF + 0x1c) = 0;
                *(u16 *) (frame.bF + 0x30) = 0xac;
                *(u16 *) (frame.bF + 0x32) = 0xad;
                *(s32 *) (frame.bF + 0x24) = 5;
                Actor_PushController(player, 8, frame.bF, 0);
                *(u16 *) (frame.bD + 0x10) = data_02124634[Random_GetUpTo(2)];
                Actor_PushController(player, 0x2d, frame.bD, 0);
                *(u16 *) (frame.bE + 0x30) = 0x52;
                Actor_PushController(player, 3, frame.bE, 0);
                posPtr                     = (s32 *) (interaction->p4 + 0x78);
                posX                       = posPtr[0];
                frame.v1[0]                = posX;
                *(s32 *) (frame.bA + 0x10) = posX;
                posY                       = posPtr[1];
                frame.v1[1]                = posY;
                *(s32 *) (frame.bA + 0x14) = posY;
                posZ                       = posPtr[2];
                frame.v1[2]                = posZ;
                *(s32 *) (frame.bA + 0x18) = posZ;
                Actor_PushController(player, 0x10, frame.bA, 0);
                posPtr                     = (s32 *) (interaction->p4 + 0x78);
                posX                       = posPtr[0];
                frame.v2[0]                = posX;
                *(s32 *) (frame.bB + 0x10) = posX;
                posY                       = posPtr[1];
                frame.v2[1]                = posY;
                *(s32 *) (frame.bB + 0x14) = posY;
                posZ                       = posPtr[2];
                frame.v2[2]                = posZ;
                *(s32 *) (frame.bB + 0x18) = posZ;
                Actor_PushController(player, 0x1b, frame.bB, 0);
                IInteractable_SaveActions(interaction);
                for (j = interaction->n8; j > interaction->nc; j--) {
                    interaction->arr[j] = interaction->arr[(u32) (j - 1)];
                }
                interaction->arr[interaction->nc] = 0xc;
                interaction->nc++;
                interaction->n8++;
                if (gScreen == 0) {
                    gScreen = 1;
                } else {
                    gScreen = 0;
                }
                ControllerParams_Dtor(frame.bE);
                ControllerParams_Dtor(frame.bD);
                ControllerParams_Dtor(frame.bC);
                ControllerParams_Dtor(frame.bF);
                ControllerParams_Dtor(frame.bB);
                ControllerParams_Dtor(frame.bA);
                return 5;
            } else {
                Game_ShowPopup(gGame, 0xa1a, -1, 0, 0, 1);
                return 0;
            }
        case 0xc:
            if (CControllerManager_IsControllerActive(((u8 *) gWorld->player) + 0xe0, 8, 0) == 0) {
                return 0;
            }
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            CControllerManager_KillByType(((u8 *) gWorld->player) + 0xe0, 8, 0);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            IInteractable_RestoreActions(interaction);
            IInteractable_RefreshHud(interaction);
            return 6;
        default:
            return IInteractableMonthly_DoAction(interaction, actionIndex);
    }
}
