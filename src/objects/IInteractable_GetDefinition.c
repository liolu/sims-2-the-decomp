/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

s32 ObjectDef_GetNpc(s32 v);
s32 ObjectDef_GetObject(s32 v);

/* Returns the ObjectDef entry of the actor (+4): from the NPC table if its type is 2, the object table if 0xB,
 * else 0. */
s32 IInteractable_GetDefinition(IInteractable *self) {
    s32 scratch[1];
    s32 definition;
    CActor *owner;

    scratch[0] = 0;
    definition = 0;
    owner      = self->actor;
    switch (owner->type) {
        case 2:
            definition = ObjectDef_GetNpc(owner->id);
            break;
        case 0xB:
            definition = ObjectDef_GetObject(owner->id);
            break;
    }
    return definition;
}
