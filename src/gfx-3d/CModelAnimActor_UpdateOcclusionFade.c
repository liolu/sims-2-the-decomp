/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s32 CObjBgCollision_GetShape(void *, M2C_UNK);
s32 CShapeCube_IntersectsSegment(M2C_UNK *, s32, s32);
extern M2C_UNK gCamera;
extern GameWorld *gWorld;

/* Gradually makes an actor standing between the camera and the player transparent: alpha +0x210 moves between 0
 * and 0x1F in steps of 3. */
void CModelAnimActor_UpdateOcclusionFade(CModelAnimActor *self) {
    s32 newAlpha;
    s32 shape;

    if ((self->unk_20D != 0) && (self->unk_20F != 0)) {
        newAlpha = self->alpha;
        if (newAlpha >= 0x1F) {
            return;
        }
        newAlpha = newAlpha + 3;
        if (newAlpha > 0x1F) {
            newAlpha = 0x1F;
        }
        self->alpha = newAlpha;
        return;
    }
    if (CShapeCube_IntersectsSegment(
            &gCamera, (s32) gWorld->player + 0x78,
            (shape = CObjBgCollision_GetShape((u8 *) self + 0x24, 0), newAlpha = self->alpha, shape)) != 0) {
        if (newAlpha == 0) {
            return;
        }
        newAlpha = newAlpha - 3;
        if (newAlpha < 0) {
            newAlpha = 0;
        }
        self->alpha = newAlpha;
        return;
    }
    if (newAlpha >= 0x1F) {
        return;
    }
    newAlpha = newAlpha + 3;
    if (newAlpha > 0x1F) {
        newAlpha = 0x1F;
    }
    self->alpha = newAlpha;
}
