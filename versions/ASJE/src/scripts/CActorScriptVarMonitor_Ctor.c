/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActor_Ctor();

extern u8 CActorScriptVarMonitor_vtable;

/* Constructor of the monitor: script = script to stop (+0x19), nextScript = script to run (+0x1A), destroyAfter =
 * destroy itself afterwards (+0x1B). */
void *CActorScriptVarMonitor_Ctor(CActorScriptVarMonitor *self, s8 script, s8 nextScript, s8 destroyAfter) {
    volatile s32 pad;
    CActor_Ctor();
    self->vtable                 = &CActorScriptVarMonitor_vtable;
    self->velocity.x             = 0;
    self->velocity.y             = 0;
    *(s8 *) &self->velocity.z    = 0;
    *(s8 *) ((u8 *) self + 0x19) = script;
    *(s8 *) ((u8 *) self + 0x1A) = nextScript;
    *(s8 *) ((u8 *) self + 0x1B) = destroyAfter;
    *(u16 *) &self->unk_1C       = 0xFFFF;
    self->flags                  = self->flags & ~1;
    return self;
}
