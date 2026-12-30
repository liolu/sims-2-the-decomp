/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CollisionAnim_Unload(void *, void *);
M2C_UNK CollisionAnim_CreateShapes(void *, void *);
s32 Collision_LoadTranslateFile(void *, u16);

/* Despite its name, loads the collision shapes linked to animation anim from the table at +0x6C. */
void CActorPhysics_SetAnimCollision(CActorPhysics *self, s32 anim) {
    u16 fileId;

    if (self->unk_70 == 0) {
        return;
    }
    fileId = M2C_FIELD(((anim * 6) + self->unk_6C), u16 *, 4);
    if (fileId == self->unk_76) {
        return;
    }
    CollisionAnim_Unload((u8 *) self + 0x68, self);
    if (Collision_LoadTranslateFile((u8 *) self + 0x68, fileId) == 0) {
        return;
    }
    CollisionAnim_CreateShapes((u8 *) self + 0x68, self);
}
