/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

s32 RomBin_GetUnpacked(u16);
M2C_UNK ModelRes_LoadTextureData(void *, M2C_UNK, s32, M2C_UNK, s32);

/* Changes the top clothes texture (+0x222, model texture 3); arg2 forces the reload even without a change. */
void CActorHero_SetTopTexture(CActorHero *self, u16 fileId, s32 arg2) {
    if ((arg2 == 0) && (self->topTexture == fileId)) {
        return;
    }
    self->topTexture = fileId;
    ModelRes_LoadTextureData((u8 *) self + 0x1A4, 3, RomBin_GetUnpacked(fileId), 0x1000, 0);
}
