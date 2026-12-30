/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActorPhysics_SetCollisionAnims(void *, u16 *, u16);
M2C_UNK ModelAnim_Load(void *, u16, u16 *, u16);

/* Loads the model according to the actor's type and id, from the 8-byte tables gCharacterModels (characters),
 * gDoorModels (doors) and gObjectModels (objects). */
void CModelAnimActor_SetModel(CModelAnimActor *self, s16 actorType, s16 actorId, void *modelEntry) {
    u16 *temp_r2;

    self->type = actorType;
    self->id   = actorId;
    temp_r2    = M2C_FIELD(modelEntry, u16 **, 0);
    if (*temp_r2 == 0x135) {
        ModelAnim_Load((u8 *) &self->model, M2C_FIELD(modelEntry, u16 *, 4), NULL, 0U);
    } else {
        ModelAnim_Load((u8 *) &self->model, M2C_FIELD(modelEntry, u16 *, 4), temp_r2, M2C_FIELD(modelEntry, u16 *, 6));
    }
    CActorPhysics_SetCollisionAnims(self, M2C_FIELD(modelEntry, u16 **, 0), M2C_FIELD(modelEntry, u16 *, 6));
    if (actorType == 3) {
        self->flags = self->flags & ~4;
    }
}
