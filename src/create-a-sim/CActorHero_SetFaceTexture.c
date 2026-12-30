/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

s32 RomBin_GetUnpacked(u16);
M2C_UNK ModelRes_LoadTextureData(void *, M2C_UNK, s32, M2C_UNK, s32);

/* Changes the face texture of the player Sim (+0x220); arg2 forces the reload even without a change. */
void CActorHero_SetFaceTexture(CActorHero *self, u16 fileId, s32 arg2) {
    if ((arg2 == 0) && (self->faceTexture == fileId)) {
        return;
    }
    self->faceTexture = fileId;
    ModelRes_LoadTextureData((u8 *) self + 0x1A4, 1, RomBin_GetUnpacked(fileId), 0x1000, 0);
}
