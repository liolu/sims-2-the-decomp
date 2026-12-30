/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK NNSi_G3dModifyPolygonAttrMask(void *, M2C_UNK, M2C_UNK);

/* When +0x34 is 1, makes the player gradually transparent: alpha (+0x210) equals the counter +0x38, capped at
 * 0x1F, decreasing every frame. */
void CFailureController_Update(CFailureController *self) {
    s32 count;
    s32 opacity;
    void *modelData;

    if (self->isFading != 1) {
        return;
    }
    opacity   = self->fadeAlpha;
    modelData = self->actor->unk_1A8;
    if (opacity > 0x1F) {
        opacity = 0x1F;
    }
    NNSi_G3dModifyPolygonAttrMask(modelData + M2C_FIELD((modelData + M2C_FIELD(modelData, u16 *, 0xE)), s32 *, 0xC), 0,
                                  0x1F0000);
    self->actor->alpha = (s8) opacity;
    count              = self->fadeAlpha;
    if (count == 0) {
        return;
    }
    self->fadeAlpha = (s32) (count - 1);
    if (self->fadeAlpha == 0) {
        self->isFading = 0;
    }
}
