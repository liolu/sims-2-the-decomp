/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gState[];
extern u8 gGame[];
extern u8 gWorld[];

s32 Hotel_HasTrashInRoom(void *a);
void Game_ShowPopup(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
s32 World_IsAnyObjectInUse(s32 a);
s32 Hotel_IsPenthouseOccupied(void *a);
s32 Goal_GetPenthouseOccupantNpc(void *a);
s32 ObjectDef_GetNpc(s32 a);
s32 Text_GetString(s32 a);
void Text_SetFirstString(s32 a);
u8 Fire_GetCount(void *a, s32 b);
void CWaitForControllerParams_Ctor(void *a);
void Actor_PushController(s32 a, s32 b, void *c, s32 d);
void Game_OpenMenu(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void ControllerParams_Dtor(void *a);

/* Uses a piece of furniture from pocket pocketSlot: opens CPlacementMenu (0x14) to place it, unless the room has
 * debris, an object in use, a fire or a penthouse occupant. */
void IPocketable_UseFromPocket(u8 *self, s32 pocketSlot) {
    u8 waitParams[0x48];
    s32 t;

    if (self[0xD] == 0) {
        return;
    }
    if (Hotel_HasTrashInRoom(*(u8 **) gState + 0x4200) != 0) {
        Game_ShowPopup(*(s32 *) gGame, 0x98C, -1, 0, 0, 1);
        return;
    }
    if (World_IsAnyObjectInUse(*(s32 *) gWorld) != 0) {
        Game_ShowPopup(*(s32 *) gGame, 0x98D, -1, 0, 0, 1);
        return;
    }
    if (Hotel_IsPenthouseOccupied(*(u8 **) gState + 0x4200) != 0) {
        t = Goal_GetPenthouseOccupantNpc(*(u8 **) gState + 0x2f80);
        Text_SetFirstString(Text_GetString(*(u16 *) (ObjectDef_GetNpc(t) + 8)));
        Game_ShowPopup(*(s32 *) gGame, 0x98F, -1, 0, 0, 1);
        return;
    }
    if (Fire_GetCount(*(u8 **) gState + 0x4628, *(s32 *) (*(u8 **) gWorld + 0xF4)) != 0) {
        Game_ShowPopup(*(s32 *) gGame, 0x98E, -1, 0, 0, 1);
        return;
    }
    CWaitForControllerParams_Ctor(waitParams);
    Actor_PushController(*(s32 *) (*(u8 **) gWorld + 0xF8), 8, waitParams, 0);
    Game_OpenMenu(*(s32 *) gGame, 0x14, 1, 1, pocketSlot, 0);
    ControllerParams_Dtor(waitParams);
}
