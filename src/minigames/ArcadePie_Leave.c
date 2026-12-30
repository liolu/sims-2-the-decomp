/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_DeleteArray(s32);
M2C_UNK Mem_Delete(s32);
extern s32 gArcadePieImage;
extern s32 gArcadePie;

/* Quits Pie Factory (arcade mode 6): frees the game state and its image. */
void ArcadePie_Leave(void) {
    Mem_Delete(gArcadePie);
    gArcadePie = 0;
    Mem_DeleteArray(gArcadePieImage);
    gArcadePieImage = 0;
}
