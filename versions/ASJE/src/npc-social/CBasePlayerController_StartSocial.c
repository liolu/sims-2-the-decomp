/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
void CSocialControllerParams_Ctor(void *);
void CControllerManager_KillChildren(void *, void *);
void *Mem_New(s32, s32, s32);
s32 SocialGame_Ctor(void *, void *, s32);
void CControllerManager_SendMessage(void *, s32, void *, s32);
void ModelAnim_Stop(void *);
void Actor_PushController(void *, s32, void *, void *);
void Game_OpenMenuOnOtherScreen(s32, s32, s32, void *, s32);
void SocialGame_Start(void *);
void ControllerParams_Dtor(void *);
extern s32 gGame;

/* Message 0xC: starts a social interaction with NPC npc: creates the 0x124-byte scene object, starts controller 13
 * and opens CSocialScreen (menu 31). */
s32 CBasePlayerController_StartSocial(CBasePlayerController *self, u8 *npc) {
    s32 params[6];
    void *socialGame;

    CSocialControllerParams_Ctor(params);
    CControllerManager_KillChildren(((u8 *) self->actor) + 0xE0, self);
    socialGame = Mem_New(0x124, 3, 4);
    if (socialGame != 0) {
        socialGame = (void *) SocialGame_Ctor(socialGame, self->actor, (s32) npc);
    }
    params[4] = (s32) socialGame;
    CControllerManager_SendMessage(npc + 0x128, 8, self->actor, 2);
    ModelAnim_Stop((u8 *) &self->actor->model);
    params[4] = (s32) socialGame;
    params[5] = 0xC;
    Actor_PushController(self->actor, 0xD, params, self);
    Game_OpenMenuOnOtherScreen(gGame, 0x1F, 0, socialGame, 0);
    SocialGame_Start(socialGame);
    ControllerParams_Dtor(params);
    return 2;
}
