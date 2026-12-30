/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CActorMapExit_Open(void *);
s32 State_CanChangeRoom(void *);
void CCoreStateControllerParams_Ctor(u8 *);
void Actor_PushController(u8 *, s32, u8 *, s32);
void Game_OpenMenuOnCurrentScreen(void *, s32, s32, s32, s32);
void Game_OpenMenuOnOtherScreen(void *, s32, s32, s32, s32);
void ControllerParams_Dtor(u8 *);
u8 CScene_FindNearestEntrance(s32, s32);

typedef struct {
    u8 pad0[0x4418];
    volatile s32 t[0x29];
    u8 pad4bc[2];
    u8 a;
    u8 b;
    u8 pad4c0[0x480c - 0x44c0];
    s32 cur;
} G;

extern G *gState;
extern GameWorld *gWorld;
extern CPopupManager *gGame;

/* Takes the player out to room +0x19, entrance +0x1A: opens door +0x1C, else goes through CMap. A room under
 * construction (date at State+0x4418) leads to 0x16, or to 0x17 when less than 4 h from completion. */
void ZoneExit_Enter(Zone *zone) {
    u8 params[0x1c];
    u8 destRoom;
    u8 destEntry;
    s32 curRoom;
    s32 curTime;
    volatile s32 *buildEnd;
    u8 *menu;
    s32 menuType;

    destRoom  = zone->destRoom;
    curRoom   = gWorld->roomId;
    destEntry = zone->destEntrance;
    if ((u32) (curRoom - 0x16) <= 1) {
        destRoom  = gState->a;
        destEntry = gState->b;
    } else {
        buildEnd = gState->t;
        curTime  = gState->cur;
        if (curTime < buildEnd[destRoom]) {
            if (buildEnd[destRoom] - curTime < 0x3840) {
                destRoom = 0x17;
            } else {
                destRoom = 0x16;
            }
            gState->a = curRoom;
            destEntry = 0;
            gState->b = CScene_FindNearestEntrance((s32) gWorld->scene, (s32) gWorld->player + 0x78);
        }
    }
    if (zone->door != 0) {
        CActorMapExit_Open(zone->door);
        return;
    }
    if (State_CanChangeRoom(gState) == 0) {
        return;
    }
    menu = (u8 *) gGame->menuBottom;
    if (menu != NULL) {
        menuType = *(s32 *) (menu + 4);
    } else {
        menuType = 0x32;
    }
    if (menuType == 0xc) {
        *(s32 *) (menu + 0x6c) = 2;
    }
    CCoreStateControllerParams_Ctor(params);
    ((CCoreStateControllerParams *) params)->menuState = 2;
    Actor_PushController(*(u8 **) (((u8 *) gWorld) + 0xf8), 0x26, params, 0);
    Game_OpenMenuOnCurrentScreen(gGame, 2, 0, destRoom, destEntry);
    Game_OpenMenuOnOtherScreen(gGame, 0xc, 4, 0, 0);
    ControllerParams_Dtor(params);
}
