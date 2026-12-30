/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK Text_GetString(s32);
extern s32 gState;

/* Returns "Pick Up"(0x736), or"Can't pick up" (0x737) once the counter of this type has reached 250. */
void CInteractableCountable_GetActionText(CInteractableCountable *self) {
    if ((u32) M2C_FIELD((gState + self->counterType), u8 *, 0x24) < 0xFAU) {
        Text_GetString(0x736);
        return;
    }
    Text_GetString(0x737);
}
