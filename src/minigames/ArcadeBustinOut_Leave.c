/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_DeleteArray(s32);
M2C_UNK Mem_Delete(s32);
extern s32 gArcadeBustinOutImage;
extern s32 gArcadeBustinOut;

/* Quits Bustin' Out (arcade mode 3): frees the game state and its image. */
void ArcadeBustinOut_Leave(void) {
    Mem_Delete(gArcadeBustinOut);
    gArcadeBustinOut = 0;
    Mem_DeleteArray(gArcadeBustinOutImage);
    gArcadeBustinOutImage = 0;
}
