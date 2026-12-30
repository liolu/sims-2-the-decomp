/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_DeleteArray(s32);
M2C_UNK Mem_Delete(s32);
extern s32 gArcadeBaseball;
extern s32 gArcadeBaseballImage;

/* Leaves the Baseball machine (mode 1): frees the gArcadeBaseball state and the gArcadeBaseballImage picture; no
 * record is saved. */
void ArcadeBaseball_Leave(void) {
    Mem_Delete(gArcadeBaseball);
    gArcadeBaseball = 0;
    Mem_DeleteArray(gArcadeBaseballImage);
    gArcadeBaseballImage = 0;
}
