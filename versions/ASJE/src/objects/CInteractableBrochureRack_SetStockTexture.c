/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK ModelRes_SetImage(s32, M2C_UNK *);
M2C_UNK TexImage_LoadRawWithPalette(M2C_UNK *, u16, M2C_UNK, M2C_UNK, s32);
M2C_UNK TexImage_Dtor(M2C_UNK *);
M2C_UNK TexImage_Ctor(M2C_UNK *, s32);
extern u16 gBrochureStockImages;

/* Puts the image of stock level stockTexture (0 to 12) on the rack: file gBrochureStockImages[stockTexture], 64x64
 * 8-bit, applied to the actor model (+0x1A4). */
void CInteractableBrochureRack_SetStockTexture(CInteractableBrochureRack *self, s32 stockTexture) {
    u32 texImage[10];
    TexImage_Ctor((M2C_UNK *) texImage, 0xFFFF);
    TexImage_LoadRawWithPalette((M2C_UNK *) texImage, *(u16 *) ((u8 *) &gBrochureStockImages + stockTexture * 2), 0x40, 0x40,
                                4);
    ModelRes_SetImage((s32) self->actor + 0x1A4, (M2C_UNK *) texImage);
    TexImage_Dtor((M2C_UNK *) texImage);
}
