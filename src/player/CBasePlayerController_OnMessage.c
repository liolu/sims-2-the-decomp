/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 x, y, z;
} V3;
typedef struct {
    u16 a;
    u8 b;
    u8 pad;
    s32 c, d, e, f;
    u8 g;
} S20;

void CControllerManager_KillByType(void *, s32, s32);
void CControllerManager_KillChildren(void *, void *);
void State_SetInputLock(s32, s32, s32);
void Actor_PushController(void *, s32, void *, void *);
void ControllerParams_Dtor(void *);
void CControllerManager_SendMessage(void *, s32, void *, s32);
void CLookAtControllerParams_Ctor(void *);
s32 CBasePlayerController_ScratchLotteryTicket(void *, void *);
s32 CBasePlayerController_PickUpTrash(void *, void *);
s32 CBasePlayerController_StartUseObject(void *, void *);
s32 CBasePlayerController_StartSocial(void *, void *);
s32 CBasePlayerController_StartHighFive(void *, void *);
s32 CBasePlayerController_ResumeIdle(void *, void *);
s32 CBasePlayerController_PickUpSkillpoint(void *, void *);
void CBasePlayerController_SwitchRatSuit(void *, s32);
void CWatergunControllerParams_Ctor(void *);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
void Game_OpenMenuOnOtherScreen(s32, s32, s32, s32, s32);
void Game_OpenMenuOnCurrentScreen(s32, s32, s32, s32, s32);
extern s32 gGame;
extern u32 *gState;
extern GameWorld *gWorld;

/* Dispatches orders to the player: 0xD use, 0xC social, 0x10 trash, 0x11 water gun, 0x13 lock controls, 0x3F
 * model, 0x41 rat suit, 0x4B map, 0x54 lottery. */
s32 CBasePlayerController_OnMessage(CBasePlayerController *self, s32 message, u8 *data) {
    u8 paramsBuffer[0x5c];
    CActor *hero;
    s32 flag;
    V3 *heroVel;

    switch (message) {
        case 4:
            return CBasePlayerController_ResumeIdle(self, data);
        case 0:
            return 0;
        case 1:
            self->cameraRelative = data[0];
            return 2;
        case 0x11:
            self->watergunActive = data[0];
            if (self->watergunActive != 0) {
                CControllerManager_KillChildren(((u8 *) self->actor) + 0xe0, self);
                CWatergunControllerParams_Ctor((paramsBuffer + 0x10));
                Actor_PushController(self->actor, 0x11, (paramsBuffer + 0x10), self);
                Game_OpenMenu(gGame, 0x23, 1, 0, 0, 0);
                ControllerParams_Dtor((paramsBuffer + 0x10));
            } else {
                CControllerManager_KillByType(((u8 *) self->actor) + 0xe0, 0x11, 1);
            }
            return 2;
        case 7:
            if (self->cameraRelative == 0) {
                flag = 1;
            } else {
                flag = 0;
            }
            paramsBuffer[0] = flag;
            hero            = self->actor;
            if (hero != 0) {
                CControllerManager_SendMessage((u8 *) hero + 0x128, 1, paramsBuffer, 2);
            }
            return 2;
        case 9:
            return CBasePlayerController_StartHighFive(self, data);
        case 0xc:
            return CBasePlayerController_StartSocial(self, data);
        case 0xd:
            return CBasePlayerController_StartUseObject(self, data);
        case 0x14:
            CLookAtControllerParams_Ctor((paramsBuffer + 0x20));
            ((CLookAtControllerParams *) (paramsBuffer + 0x20))->unk_10 = data;
            Actor_PushController(self->actor, 4, (paramsBuffer + 0x20), self);
            ((V3 *) (paramsBuffer + 0x34))->x = 0;
            ((V3 *) (paramsBuffer + 0x34))->y = 0;
            ((V3 *) (paramsBuffer + 0x34))->z = 0;
            hero                              = self->actor;
            ((V3 *) (paramsBuffer + 4))->x    = ((V3 *) (paramsBuffer + 0x34))->x;
            ((V3 *) &hero->velocity.x)->x     = ((V3 *) (paramsBuffer + 0x34))->x;
            ((V3 *) (paramsBuffer + 4))->y    = ((V3 *) (paramsBuffer + 0x34))->y;
            heroVel                           = (V3 *) &hero->velocity.x;
            heroVel->y                        = ((V3 *) (paramsBuffer + 0x34))->y;
            ((V3 *) (paramsBuffer + 4))->z    = ((V3 *) (paramsBuffer + 0x34))->z;
            heroVel->z                        = ((V3 *) (paramsBuffer + 0x34))->z;
            ControllerParams_Dtor((paramsBuffer + 0x20));
            return 2;
        case 0xe:
            ((S20 *) (paramsBuffer + 0x40))->a = *(u16 *) data;
            ((S20 *) (paramsBuffer + 0x40))->b = data[2];
            ((S20 *) (paramsBuffer + 0x40))->c = *(s32 *) (data + 4);
            ((S20 *) (paramsBuffer + 0x40))->d = *(s32 *) (data + 8);
            ((S20 *) (paramsBuffer + 0x40))->e = *(s32 *) (data + 0xc);
            ((S20 *) (paramsBuffer + 0x40))->f = *(s32 *) (data + 0x10);
            ((S20 *) (paramsBuffer + 0x40))->g = data[0x14];
            Actor_PushController(self->actor, 0x20, paramsBuffer + 0x40, self);
            ControllerParams_Dtor(paramsBuffer + 0x40);
            return 2;
        case 0x10:
            return CBasePlayerController_PickUpTrash(self, data);
        case 0x13:
            State_SetInputLock((s32) gWorld->player, data[0] != 0 ? 1 : 0, 0);
            return 2;
        case 0x18:
            self->unk_7A = *(s32 *) data;
            return 2;
        case 0x17:
            self->unk_7C = *(s32 *) data;
            return 2;
        case 0x1a:
            self->unk_7E = *(s32 *) data;
            return 2;
        case 0x1b:
            self->hiddenActor = data;
            return 2;
        case 0x21:
            return CBasePlayerController_PickUpSkillpoint(self, data);
        case 0x4b:
            Game_OpenMenuOnCurrentScreen(gGame, 2, 0xe, (s32) data, (s32) data == 0xe ? 1 : 0);
            Game_OpenMenuOnOtherScreen(gGame, 0xc, 4, 0, 0);
            return 2;
        case 0x3f:
            self->pendingModel = (s32) data;
            *gState |= 0x80;
            return 2;
        case 0x41:
            if (data[0] != 0) {
                CBasePlayerController_SwitchRatSuit(self, 1);
            } else {
                CBasePlayerController_SwitchRatSuit(self, -1);
            }
            return 2;
        case 0x54:
            return CBasePlayerController_ScratchLotteryTicket(self, data);
        case 0x55:
            *(u32 *) (data + 4) |= 0x82;
            return 2;
        default:
            return 0;
    }
}
