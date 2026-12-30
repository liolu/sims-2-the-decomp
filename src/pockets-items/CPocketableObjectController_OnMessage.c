/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Pocket_AddItem(void *, s32);
extern GameState *gState;

/* Message 10: if fewer than 6 objects are in the pockets (State+0x215C), adds object +0x28 to a pocket and removes
 * the actor from the room. */
s32 CPocketableObjectController_OnMessage(CPocketableObjectController *self, s32 message) {
    CActor *actor;

    if (message == 0xA) {
        if (gState->pocketCount < 6) {
            Pocket_AddItem(gState->player, self->objectId);
            actor        = self->actor;
            actor->flags = actor->flags | 0x82;
        }
        return 0;
    }
    return 0;
}
