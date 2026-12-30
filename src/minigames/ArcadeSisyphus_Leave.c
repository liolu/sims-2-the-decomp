/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_DeleteArray(s32);
M2C_UNK Mem_Delete(s32);
extern s32 gArcadeSisyphus;
extern s32 gArcadeSisyphusImage;

/* Quits the Sisyphus machine (mode 5): frees its state and image. */
void ArcadeSisyphus_Leave(void) {
    Mem_Delete(gArcadeSisyphus);
    gArcadeSisyphus = 0;
    Mem_DeleteArray(gArcadeSisyphusImage);
    gArcadeSisyphusImage = 0;
}
