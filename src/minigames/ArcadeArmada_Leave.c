/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_DeleteArray(s32);
M2C_UNK Mem_Delete(s32);
extern s32 gArcadeArmada;
extern s32 gArcadeArmadaImage;

/* Leaves Space Armada (mode 0 of the gArcadeModes table): frees the gArcadeArmada state and the gArcadeArmadaImage
 * picture. */
void ArcadeArmada_Leave(void) {
    Mem_Delete(gArcadeArmada);
    gArcadeArmada = 0;
    Mem_DeleteArray(gArcadeArmadaImage);
    gArcadeArmadaImage = 0;
}
