/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
void CModelAnimActor_EnableControllers(void *, s32);
void CModelAnimActor_SetModel(void *, s32, u16, void *);
void CActorObject_Ctor();
void NNSi_G3dModifyPolygonAttrMask(void *, s32, s32);
extern u8 gDoorModels[];
extern u8 CActorMapExit_vtable[];

/* Constructor of a CActorMapExit door or exit: loads the model of the given id (doorId, table gDoorModels) and
 * puts it in the closed state. */
u8 *CActorMapExit_Ctor(CActorMapExit *self, s32 doorId, s32 arg2) {
    volatile s32 scales[2];
    u8 *resource;

    CActorObject_Ctor();
    self->vtable     = CActorMapExit_vtable;
    self->doorState  = 0;
    self->closeTimer = 0;
    self->unk_213    = 0xff;
    self->unk_214    = arg2;
    CModelAnimActor_SetModel(self, 0xf, (u16) doorId, gDoorModels + (doorId << 3));
    self->flags |= 0x20000;
    if (doorId != 0x1d) {
        resource = self->modelData;
        NNSi_G3dModifyPolygonAttrMask(resource + *(s32 *) (resource + *(u16 *) (resource + 0xe) + 0xc), 0, 0x1f0000);
    }
    CModelAnimActor_EnableControllers(self, 0);
    self->animStatus &= ~0x40;
    scales[0]     = 0x2000;
    scales[1]     = 0x2000;
    self->unk_1F4 = 0x2000;
    self->flags |= 0x20000;
    return ((u8 *) self);
}
