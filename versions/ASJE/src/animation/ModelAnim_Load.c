/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Model_Load();

/* Loads model model and attaches the animation table animTable to it (animCount entries of 6 bytes: id, file). */
void ModelAnim_Load(void *anim, s32 model, s32 animTable, s16 animCount) {
    Model_Load();
    M2C_FIELD(anim, s16 *, 0xAE) = animCount;
    M2C_FIELD(anim, s32 *, 0x68) = animTable;
    M2C_FIELD(anim, u16 *, 0xAC) = (u16) (M2C_FIELD(anim, u16 *, 0xAC) | 0x10);
}
