/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void CActorPhysics_Ctor(void *);
void *CControllerManager_Ctor(void *);
void *ModelAnim_Ctor(void *);
void CControllerManager_SetOwner(void *, void *);
void MIi_CpuClear32(s32, void *, s32);
extern u8 CModelAnimActor_vtable;

/* CModelAnimActor constructor used by derived classes; initializes model (+0x14C), lights (+0x138) and alpha. */
void *CModelAnimActor_Ctor(CModelAnimActor *self) {
    volatile s32 zero;

    CActorPhysics_Ctor(self);
    self->vtable = &CModelAnimActor_vtable;
    CControllerManager_Ctor((u8 *) self + 0xE0);
    self->interactable     = 0;
    self->user             = 0;
    self->soundHandle      = -1;
    *(u8 *) &self->unk_148 = 0x14;
    ModelAnim_Ctor((u8 *) &self->model);
    self->unk_20C    = 1;
    self->unk_20D    = 0;
    self->unk_20E    = 0;
    self->unk_20F    = 0;
    self->alpha      = 0x1F;
    self->flags      = self->flags | 0x10000000;
    self->classLevel = 3;
    CControllerManager_SetOwner((u8 *) self + 0xE0, self);
    self->flags = self->flags | 0x800000;
    zero        = 0;
    MIi_CpuClear32(zero, (u8 *) self + 0x138, 0xC);
    return self;
}
