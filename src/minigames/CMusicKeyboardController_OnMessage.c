/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CMessageControllerParams_Ctor(void *);
void Actor_PushController(u8 *, s32, void *, s32);
void CUseObjectControllerParams_Ctor(void *);
void CControllerManager_SendMessage(u8 *, s32, void *, s32);
void Game_OpenMenu(u8 *, s32, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);
void CScene_PlayMusic(u8 *);
s32 State_GetFlag(u8 *, s32);
void State_SetFlag(u8 *, s32, s32);
extern u8 *gGame;
extern GameWorld *gWorld;
extern u8 *gState;

/* Messages 10 and 11 seat the Sim and open the music game (menu 18, mode 0 or 1); 0x3D restarts the music and
 * shows text 0x6E2 once (flag 0x52). */
s32 CMusicKeyboardController_OnMessage(CMusicKeyboardController *self, s32 message, u8 *target) {
    u8 params[0x74];
    u8 *g;

    switch (message) {
        case 10:
        case 11:
            CMessageControllerParams_Ctor(params);
            *(u8 **) (params + 0x10)                       = *(u8 **) (((u8 *) self) + 4);
            ((CMessageControllerParams *) params)->message = 0x3d;
            Actor_PushController(target, 0x21, params, 0);
            CUseObjectControllerParams_Ctor(params + 0x1c);
            ((CUseObjectControllerParams *) (params + 0x1C))->targetObject = self->actor;
            ((CUseObjectControllerParams *) (params + 0x1C))->startAnim    = 0x135;
            ((CUseObjectControllerParams *) (params + 0x1C))->unk_24       = 0;
            ((CUseObjectControllerParams *) (params + 0x1C))->unk_28       = 0;
            ((CUseObjectControllerParams *) (params + 0x1C))->loopAnim     = 0x59;
            ((CUseObjectControllerParams *) (params + 0x1C))->unk_50       = 0x5a;
            ((CUseObjectControllerParams *) (params + 0x1C))->unk_52       = 0x5b;
            ((CUseObjectControllerParams *) (params + 0x1C))->endAnim      = 0x1a;
            ((CUseObjectControllerParams *) (params + 0x1C))->unk_56       = 0x14;
            CControllerManager_SendMessage(target + 0x128, 0xd, params + 0x1c, 2);
            Game_OpenMenu(gGame, 0x12, 1, (s32) ((message == 10) ? (char *) 0 : (char *) 1), 0, 0);
            ControllerParams_Dtor(params + 0x1c);
            ControllerParams_Dtor(params);
            return 2;
        case 0x3d:
            CScene_PlayMusic((u8 *) gWorld->scene);
            if (State_GetFlag(gState, 0x51) != 0 && State_GetFlag(gState, 0x52) == 0) {
                State_SetFlag(gState, 0x52, 1);
                g                                        = gGame;
                ((CPopupManager *) g)->pendingPopupText  = 0x6e2;
                ((CPopupManager *) g)->pendingPopupTitle = -1;
                g[0xe40]                                 = 0;
            }
            return 2;
        default:
            return 0;
    }
}
