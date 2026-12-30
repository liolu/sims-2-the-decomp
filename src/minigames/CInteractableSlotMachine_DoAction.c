/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CControllerManager_SendMessage(void *, M2C_UNK, void *, M2C_UNK);
s32 IInteractablePlaceable_DoAction();
M2C_UNK Sound_Play(M2C_UNK);
extern GameState *gState;
extern GameWorld *gWorld;
extern s32 gScreen;

/* Slot machine: 0x18 "Insert Coin" requires at least $1 and a free machine, plays sound 0xFC and sends message
 * 0xA. */
s32 CInteractableSlotMachine_DoAction(CInteractableSlotMachine *self, s32 action) {
    if (M2C_FIELD(((u8 *) self + action), u8 *, 0x10) == 0x18) {
        if ((gState->money >= 1) && (self->actor->user == NULL)) {
            Sound_Play(0xFC);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            gWorld->player->user = (void *) self->actor;
            self->actor->user    = (void *) gWorld->player;
            CControllerManager_SendMessage(((u8 *) self->actor) + 0x128, 0xA, gWorld->player, 2);
            if (gScreen == 0) {
                gScreen = 1;
            } else {
                gScreen = 0;
            }
            return 6;
        }
        return 0;
    }
    return IInteractablePlaceable_DoAction(self, action);
}
