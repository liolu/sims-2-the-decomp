/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void CControllerManager_Update(M2C_UNK);
void CModelAnimActor_PlayAnimSounds(M2C_UNK);
void CModelAnimActor_UpdateOcclusionFade(M2C_UNK);
void CActorPhysics_Update(M2C_UNK);
void ModelAnim_Update(M2C_UNK);

/* Updates a 3D model actor: controllers (if +0x20C), physics, animation, sounds and occlusion fade. */
void CModelAnimActor_Update(s32 actorAddr) {
    u16 actorId;
    void *linkedActor;

    if (M2C_FIELD(actorAddr, u8 *, 0x20C) != 0) {
        CControllerManager_Update(actorAddr + 0xE0);
    }
    CActorPhysics_Update(actorAddr);
    ModelAnim_Update(actorAddr + 0x14C);
    CModelAnimActor_PlayAnimSounds(actorAddr);
    if ((M2C_FIELD(actorAddr, u16 *, 0xC) == 0xB) && ((actorId = M2C_FIELD(actorAddr, u16 *, 0xA), (actorId == 2)) ||
                                                      (((u32) actorId >= 0x11U) && ((u32) actorId <= 0x16U)))) {
        CModelAnimActor_UpdateOcclusionFade(actorAddr);
    }
    linkedActor = M2C_FIELD(actorAddr, void **, 0x134);
    if (linkedActor == NULL) {
        return;
    }
    if (M2C_FIELD(linkedActor, s32 *, 0x134) == actorAddr) {
        return;
    }
    if (M2C_FIELD(actorAddr, u16 *, 0xC) != 2) {
        M2C_FIELD(actorAddr, void **, 0x134) = NULL;
    }
}
