/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CModelAnimActor_SetModel(void *, s32, u16, void *);
s32 CModelAnimActor_Ctor(void *);
s32 CActorObject_InitBehaviour(void *, s32);
s32 CListManager_SetBlockSize(void *, s32);
s32 NNSi_G3dModifyMatFlag(void *, s32, s32);
extern u8 gObjectModels;
extern u8 CActorObject_vtable;

/* Builds a world object from its id (objectId): loads the model, prepares 5 controller slots and installs its
 * behaviour. */
void *CActorObject_CtorFromId(CActorObject *self, s32 objectId) {
    u8 *modelData;
    u32 *flagsPtr;

    CModelAnimActor_Ctor(self);
    self->vtable = &CActorObject_vtable;
    CListManager_SetBlockSize((u8 *) self + 0xE0, 5);
    CModelAnimActor_SetModel(self, 0xB, (u16) objectId, &gObjectModels + objectId * 8);
    if (objectId == 0x100) {
        modelData = self->modelData;
        NNSi_G3dModifyMatFlag(modelData + *(s32 *) (modelData + *(u16 *) (modelData + 0xE) + 0xC), 1, 0x40);
        modelData = self->modelData;
        NNSi_G3dModifyMatFlag(modelData + *(s32 *) (modelData + *(u16 *) (modelData + 0xE) + 0xC), 1, 0x80);
    }
    self->flags |= 0x20000;
    flagsPtr = (u32 *) &self->flags;
    if (((u16 *) (&gObjectModels + 6))[objectId * 4] == 0) {
        *flagsPtr |= 0x40;
    }
    CActorObject_InitBehaviour(self, 1);
    return self;
}
