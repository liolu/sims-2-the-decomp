/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_DeleteArray(s32);
M2C_UNK Mem_Delete(s32);
extern s32 gArcadeMazeImage;
extern s32 gArcadeMaze;

/* Quits the maze arcade game: frees its state and image. */
void ArcadeMaze_Leave(void) {
    Mem_Delete(gArcadeMaze);
    gArcadeMaze = 0;
    Mem_DeleteArray(gArcadeMazeImage);
    gArcadeMazeImage = 0;
}
