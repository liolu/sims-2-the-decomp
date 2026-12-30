/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK gState;
extern M2C_UNK gWorld;
void CInteractableElevator_GoToRoom(u8 *, s32);
void State_SetFlag(void *, s32, s32);
void CAnimationControllerParams_Ctor(u8 *, void *);
void Actor_PushController(void *, s32, u8 *, s32);
void ControllerParams_Dtor(u8 *);

/* Elevator: 0x4A goes to the lobby (0xD), 0x4B to the 2nd floor (0x1B), 0x4C to the penthouse (0x14), 0x4D to the
 * terrace (0x13); 0x50 hacks the penthouse access (flag 0x2E cleared). */
s32 CInteractableElevator_DoAction(u8 *self, s32 action) {
    u8 params[0x40];
    u8 *world;
    u8 *player;
    u8 actionId;

    actionId = self[0x10 + action];
    switch (actionId) {
        case 0x4A:
            CInteractableElevator_GoToRoom(self, 0xD);
            break;
        case 0x4B:
            CInteractableElevator_GoToRoom(self, 0x1B);
            break;
        case 0x4C:
            CInteractableElevator_GoToRoom(self, 0x14);
            break;
        case 0x50:
            CInteractableElevator_GoToRoom(self, 0x14);
            State_SetFlag(*(void **) &gState, 0x2E, 0);
            world  = *(u8 **) &gWorld;
            player = *(u8 **) (world + 0xF8);
            CAnimationControllerParams_Ctor(params, world);
            *(u16 *) (params + 0x30) = 0x17;
            *(s32 *) (params + 0x10) = 0xD5;
            Actor_PushController(player, 3, params, 0);
            *(u16 *) (params + 0x30) = 0x16;
            *(s32 *) (params + 0x10) = 0xC1;
            Actor_PushController(player, 3, params, 0);
            *(u16 *) (params + 0x30) = 0x15;
            *(s32 *) (params + 0x10) = -1;
            Actor_PushController(player, 3, params, 0);
            ControllerParams_Dtor(params);
            break;
        case 0x4D:
            CInteractableElevator_GoToRoom(self, 0x13);
            break;
    }
    return 2;
}
