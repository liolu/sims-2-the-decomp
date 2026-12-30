/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 GPMenu_CTargetSelector_vtable;
s32 FX_ModS32(s32 a, s32 b);
void IActorStylus_BaseDtor(u8 *p);
void Mem_Delete(u8 *p);

/* Destroys a target icon, returns its number to the queue of the tab and frees its memory. */
void *GPMenu_CTargetSelector_DeletingDtor(GPMenu_CTargetSelector *self) {
    u8 *r6;
    s32 idx;
    u16 r5;

    self->vtable         = &GPMenu_CTargetSelector_vtable;
    r5                   = self->id;
    r6                   = (u8 *) self->scale.x + 0x18;
    idx                  = FX_ModS32(*(s32 *) (r6 + 0x24) + *(s32 *) (r6 + 0x28), 9);
    ((s32 *) r6)[idx]    = r5;
    *(s32 *) (r6 + 0x28) = *(s32 *) (r6 + 0x28) + 1;
    IActorStylus_BaseDtor(((u8 *) self));
    Mem_Delete(((u8 *) self));
    return self;
}
