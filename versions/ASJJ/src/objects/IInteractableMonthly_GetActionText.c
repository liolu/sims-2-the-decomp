/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
M2C_UNK Text_SetFirstNumber(s32);
M2C_UNK Text_GetString(s32);
void *ObjectDef_GetObject(u16);

/* Returns the action text (0x735 + number); for buy 0x5E, puts the ObjectDef price (+0xE) times 2 into the text. */
void IInteractableMonthly_GetActionText(IInteractableMonthly *self, s32 action) {
    u8 *actionPtr;
    actionPtr = (u8 *) self + 0x10 + action;
    if (*actionPtr == 0x5E) {
        Text_SetFirstNumber((s32) M2C_FIELD(ObjectDef_GetObject(self->actor->id), s16 *, 0xE) << 1);
    }
    Text_GetString(*actionPtr + 0x735);
}
