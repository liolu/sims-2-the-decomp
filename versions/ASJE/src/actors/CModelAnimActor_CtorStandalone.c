/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 CModelAnimActor_vtable;
void CActorPhysics_Ctor(u8 *);
void CControllerManager_Ctor(u8 *);
void ModelAnim_Ctor(u8 *);
void CControllerManager_SetOwner(u8 *, u8 *);
void MIi_CpuClear32(s32, u8 *, s32);

/* CModelAnimActor constructor used on its own, e.g. for scene characters; initializes model, lights and
 * controllers. */
u8 *CModelAnimActor_CtorStandalone(u8 *self) {
    volatile s32 zero;

    CActorPhysics_Ctor(self);
    ((CModelAnimActor *) self)->vtable = &CModelAnimActor_vtable;
    CControllerManager_Ctor(self + 0xE0);
    ((CModelAnimActor *) self)->interactable = 0;
    ((CModelAnimActor *) self)->user         = 0;
    ((CModelAnimActor *) self)->soundHandle  = -1;
    self[0x148]                              = 0x14;
    ModelAnim_Ctor((u8 *) &((CModelAnimActor *) self)->model);
    ((CModelAnimActor *) self)->unk_20C = 1;
    ((CModelAnimActor *) self)->unk_20D = 0;
    ((CModelAnimActor *) self)->unk_20E = 0;
    ((CModelAnimActor *) self)->unk_20F = 0;
    ((CModelAnimActor *) self)->alpha   = 0x1F;
    ((CModelAnimActor *) self)->flags |= 0x10000000;
    ((CModelAnimActor *) self)->classLevel = 3;
    CControllerManager_SetOwner(self + 0xE0, self);
    ((CModelAnimActor *) self)->flags |= 0x800000;
    zero = 0;
    MIi_CpuClear32(zero, self + 0x138, 0xC);
    return self;
}
