/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);
void *Mem_NewArray(M2C_UNK, M2C_UNK, M2C_UNK);
void *Mem_New(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK ArcadeBustinOut_LoadWall();
M2C_UNK ModelRes_LoadPaletteData(s32, M2C_UNK, M2C_UNK *, M2C_UNK, s32, s32);
extern M2C_UNK data_02124b24;
extern GameState *gState;
extern void *gArcadeBustinOutImage;
extern BustinOutState *gArcadeBustinOut;

/* Starts the Bustin' Out brick breaker on arcade machine arg0; non-zero isDemo means a demo played by the machine.
 * Reads the record from State+0x4688. */
void ArcadeBustinOut_Enter(s32 arg0, s8 isDemo) {
    void *state;
    void *image;

    state            = Mem_New(0xAC, 3, 4);
    gArcadeBustinOut = state;
    Mem_Set(state, 0, 0xAC);
    image                 = Mem_NewArray(0x1000, 3, 4);
    gArcadeBustinOutImage = image;
    Mem_Set(image, 0, 0x1000);
    gArcadeBustinOut->machine = arg0;
    ModelRes_LoadPaletteData(gArcadeBustinOut->machine + 0x1A4, 1, &data_02124b24, 8, 0, 0);
    gArcadeBustinOut->isDemo = isDemo;
    gArcadeBustinOut->record = (s32) (s32) gState->bustinOutRecord;
    ArcadeBustinOut_LoadWall();
    gArcadeBustinOut->paddleX     = 0x3C;
    gArcadeBustinOut->paddleSpeed = 0;
    gArcadeBustinOut->score       = 0;
    gArcadeBustinOut->ballX       = 0x3C;
    gArcadeBustinOut->ballY       = 0x70;
    gArcadeBustinOut->ballSpeedX  = 0;
    gArcadeBustinOut->ballSpeedY  = 0;
    gArcadeBustinOut->ballHeld    = 1;
}
