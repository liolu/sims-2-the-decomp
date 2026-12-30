/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK RomBin_Unload(s32);
M2C_UNK Mem_DeleteArray(s32);
M2C_UNK Mem_Delete(void *);
extern GameState *gState;
extern s32 data_0213f444;
extern void *gArcadeCopter;
extern s32 gArcadeCopterImage;

/* Quits the Copter machine (mode 4): saves the record to State+0x4694, frees state and images, then unloads tile
 * file 0x1E25. */
void ArcadeCopter_Leave(void) {
    gState->unk_4694 = (s32) M2C_FIELD(gArcadeCopter, s32 *, 0x4C);
    Mem_Delete(gArcadeCopter);
    gArcadeCopter = NULL;
    Mem_DeleteArray(gArcadeCopterImage);
    gArcadeCopterImage = 0;
    Mem_DeleteArray(data_0213f444);
    data_0213f444 = 0;
    RomBin_Unload(0x1E25);
}
