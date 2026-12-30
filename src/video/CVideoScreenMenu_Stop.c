/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Video_Close(M2C_UNK *);
s32 Video_IsFinished(M2C_UNK *);
M2C_UNK Render3D_SetVramMode(s32, M2C_UNK, M2C_UNK);
extern M2C_UNK gVideoScreenMenuObject;
extern s32 gRenderer;

/* Closes the video screen: stops the video if it is still playing and puts the 3D VRAM back in mode 4. */
void CVideoScreenMenu_Stop(void) {
    if (Video_IsFinished(&gVideoScreenMenuObject) == 0) {
        Video_Close(&gVideoScreenMenuObject);
    }
    Render3D_SetVramMode(gRenderer, 4, 0);
}
