/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern s32 gScreen;
extern s32 data_027e0004;
extern u8 gActorLists;
extern s32 gGame;
extern GameState *gState;
extern GameWorld *gWorld;

void State_MarkPauseTime(void *a);
void CWaitForControllerParams_Ctor(void *a);
void *CListManager_GetHead(void *a);
void Actor_PushController(void *a, s32 b, void *c, s32 d);
void G3X_SetFog(s32 a, s32 b, s32 c, s32 d);
s8 Bg_IsLayerVisible(s32 a);
void Bg_HideLayer(s32 a);
void RoomLight_Load(void *a, s32 b);
void Game_ShowPopup(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void ControllerParams_Dtor(void *a);

/* Pauses the game: freezes and hides the actors, plays player animation 0xAC, turns off the fog, shows the "Game
 * Paused" popup (texts 0x16, 0x17) and sets +0x68 to 3. */
void GPMenu_CCore_Pause(GPMenu_CCore *self) {
    u8 params[0x4C];
    u8 *actorList;
    u8 *node;
    CActor *actor;

    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    State_MarkPauseTime(gState);
    actorList = (u8 *) &gActorLists + gScreen * 0x34;
    CWaitForControllerParams_Ctor(params);
    node = CListManager_GetHead(actorList);
    while (node != NULL) {
        ((u8 *) actor) = *(u8 **) node;
        if ((*(volatile s32 *) ((u8 *) &actor->flags) & 1) == 1) {
            *(volatile s32 *) ((u8 *) &actor->flags) = *(volatile s32 *) ((u8 *) &actor->flags) | 0x2000000;
            *(volatile s32 *) ((u8 *) &actor->flags) = *(volatile s32 *) ((u8 *) &actor->flags) & ~1;
        }
        node = *(u8 **) (node + 4);
    }

    gWorld->player->flags &= ~0x2000000;
    gWorld->player->flags |= 1;
    self->wasInPauseAnim                                = (gWorld->player->anim == 0xAC);
    ((CWaitForControllerParams *) params)->waitAnim     = 0xAC;
    ((CWaitForControllerParams *) params)->variantAnimA = 0xAD;
    ((CWaitForControllerParams *) params)->duration     = 0;
    Actor_PushController(gWorld->player, 8, params, 0);
    G3X_SetFog(0, 0, 4, 0);
    self->layerWasVisible = (u8) Bg_IsLayerVisible(3);
    Bg_HideLayer(3);
    if (gState->unk_44C0 > 0) {
        RoomLight_Load(gWorld->light, 0x22);
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    self->menuState = 3;
    data_027e0004   = data_027e0004 | 8;
    Game_ShowPopup(gGame, 0x17, 0x16, 0, 0, 1);
    ControllerParams_Dtor(params);
}
