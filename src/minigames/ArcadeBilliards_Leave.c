/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_DeleteArray(s32);
M2C_UNK Mem_Delete(s32);
extern s32 gArcadeBilliards;
extern s32 gArcadeBilliardsImage;

/* Leaves the Billiards machine (mode 7): frees the gArcadeBilliards state and the gArcadeBilliardsImage picture. */
void ArcadeBilliards_Leave(void) {
    Mem_Delete(gArcadeBilliards);
    gArcadeBilliards = 0;
    Mem_DeleteArray(gArcadeBilliardsImage);
    gArcadeBilliardsImage = 0;
}
