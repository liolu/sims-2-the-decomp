/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02011734Obj {
    u8 unk_000[0xA];
    u16 unk_00A;
    u16 unk_00C;
    u8 unk_00E[0x126];
    struct Func02011734Obj *unk_134;
    u8 unk_138[0xD4];
    u8 unk_20C;
} Func02011734Obj;

void CControllerManager_Update(M2C_UNK);
void CModelAnimActor_PlayAnimSounds(M2C_UNK);
void CModelAnimActor_UpdateOcclusionFade(M2C_UNK);
void CActorPhysics_Update(M2C_UNK);
void ModelAnim_Update(M2C_UNK);

/* Updates a 3D model actor: controllers (if +0x20C), physics, animation, sounds and occlusion fade. */
void CModelAnimActor_Update(s32 actorAddr) {
    Func02011734Obj *actorObj = (Func02011734Obj *) actorAddr;
    u16 actorId;
    Func02011734Obj *linkedActor;

    if (actorObj->unk_20C != 0) {
        CControllerManager_Update(actorAddr + 0xE0);
    }
    CActorPhysics_Update(actorAddr);
    ModelAnim_Update(actorAddr + 0x14C);
    CModelAnimActor_PlayAnimSounds(actorAddr);
    if ((actorObj->unk_00C == 0xB) &&
        ((actorId = actorObj->unk_00A, (actorId == 2)) || (((u32) actorId >= 0x11U) && ((u32) actorId <= 0x16U)))) {
        CModelAnimActor_UpdateOcclusionFade(actorAddr);
    }
    linkedActor = actorObj->unk_134;
    if (linkedActor == NULL) {
        return;
    }
    if (linkedActor->unk_134 == actorObj) {
        return;
    }
    if (actorObj->unk_00C != 2) {
        actorObj->unk_134 = NULL;
    }
}
