/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);
void *Mem_NewArray(M2C_UNK, M2C_UNK, M2C_UNK);
void *Mem_New(M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK ModelRes_LoadPaletteData(s32, M2C_UNK, M2C_UNK *, M2C_UNK, s32, s32);
extern M2C_UNK data_02125d50;
extern GameState *gState;
extern SisyphusState *gArcadeSisyphus;
extern void *gArcadeSisyphusImage;

/* Starts the Sisyphus machine machine; non-zero isDemo means a demo without record. Starting momentum 16, record
 * read from State+0x4698. */
void ArcadeSisyphus_Enter(s32 machine, s8 isDemo) {
    void *state;
    void *image;

    state           = Mem_New(0x4C, 3, 4);
    gArcadeSisyphus = state;
    Mem_Set(state, 0, 0x4C);
    image                = Mem_NewArray(0x1000, 3, 4);
    gArcadeSisyphusImage = image;
    Mem_Set(image, 0, 0x1000);
    gArcadeSisyphus->machine = machine;
    ModelRes_LoadPaletteData(gArcadeSisyphus->machine + 0x1A4, 1, &data_02125d50, 8, 0, 0);
    gArcadeSisyphus->isDemo           = isDemo;
    gArcadeSisyphus->record           = gState->unk_4698;
    gArcadeSisyphus->phase            = 0;
    gArcadeSisyphus->prevPhase        = 0;
    gArcadeSisyphus->animFrame        = 0;
    gArcadeSisyphus->slopeSteps       = 4;
    gArcadeSisyphus->countdownDelay   = 0xA;
    gArcadeSisyphus->countdown        = gArcadeSisyphus->countdownDelay;
    gArcadeSisyphus->animFrame        = 0;
    gArcadeSisyphus->momentum         = 0x10;
    gArcadeSisyphus->speedupCount     = 0;
    gArcadeSisyphus->countdownDelay   = 5;
    gArcadeSisyphus->countdown        = gArcadeSisyphus->countdownDelay;
    gArcadeSisyphus->speedupLimit     = 1;
    gArcadeSisyphus->score            = 0;
    gArcadeSisyphus->framesSincePress = 0xA;
}
