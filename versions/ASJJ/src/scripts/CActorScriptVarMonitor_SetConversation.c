#include "classes.h"
#include "game.h"
#include "m2c.h"

/* Switches the monitor to mode 3: it will open the conversation (menu 0xE) with the two parameters stored at +0x10
 * and +0x14. */
void CActorScriptVarMonitor_SetConversation(CActorScriptVarMonitor *self, s32 firstParam, s32 secondParam) {
    self->velocity.x            = firstParam;
    self->velocity.y            = secondParam;
    M2C_FIELD(self, s8 *, 0x18) = 3;
}
