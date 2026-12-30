/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
M2C_UNK CScene_UpdateWallFade(void *, u16);
u32 Room_GetModelCount(s32);

/* Updates wall fading for each model of the room that has collision groups. */
void CScene_UpdateWallFades(CScene *self) {
    u16 modelIndex;
    u32 modelCount;
    u32 zero;
    zero       = 0;
    modelIndex = 0;
    modelCount = Room_GetModelCount(self->roomId);
    if (modelCount <= zero) {
        return;
    }
    do {
        if (*(s32 *) ((u8 *) self + (modelIndex * 4) + 0x20) != 0) {
            CScene_UpdateWallFade(self, modelIndex);
        }
        modelIndex += 1;
    } while ((u32) modelIndex < Room_GetModelCount(self->roomId));
}
