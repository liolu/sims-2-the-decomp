/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

void CFailureControllerParams_Ctor(void *);
void Actor_PushController(s32, s32, void *, s32);
void ControllerParams_Dtor(void *);
extern GameWorld *gWorld;
extern CPopupManager *gGame;
extern s32 data_0211fa04;
extern s32 data_0211fa18;

/* Makes the player break down (controller 0x33) when the gauge is empty; the scene depends on menu 0x2A, room 10
 * or the current urge. */
void Sanity_StartCollapse(u8 *sanity) {
    s32 currentRoom;
    s32 hero;
    s32 inMenu2A;
    s32 menuType;
    u8 *q;
    s32 failParams[8];

    hero        = (s32) gWorld->player;
    currentRoom = gWorld->roomId;
    CFailureControllerParams_Ctor(failParams);
    q = (u8 *) gGame->menuBottom;
    if (q != 0) {
        menuType = *(s32 *) (q + 4);
    } else {
        menuType = 0x32;
    }
    inMenu2A = (menuType == 0x2A);
    if (sanity[0x75] != 0 || inMenu2A != 0) {
        failParams[4] = 9;
        failParams[5] = (inMenu2A != 0) ? 0x15 : 0x11;
    } else {
        if (currentRoom == 0xA) {
            failParams[4] = 6;
            failParams[5] = 0x11;
        } else if (*(s32 *) (sanity + 0x50) == -1) {
            failParams[4] = 0;
            failParams[5] = 0x11;
        } else {
            failParams[4] = ((s32 *) &data_0211fa04)[*(s32 *) (sanity + 0x50)];
            failParams[5] = ((s32 *) &data_0211fa18)[*(s32 *) (sanity + 0x50)];
        }
    }
    Actor_PushController(hero, 0x33, failParams, 0);
    ControllerParams_Dtor(failParams);
}
