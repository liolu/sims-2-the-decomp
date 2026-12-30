/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 data_0211e0bc[];
extern u8 gArcadeModes[];
extern u8 data_0211e0c8[];

void ModelRes_LoadPaletteData(u8 *a, s32 b, u8 *c, s32 d, s32 e, s32 f);

/* Loads the machine palette and draws a first demo frame of game +0x28 through the gArcadeModes table. */
void CArcadeController_OnActivate(CArcadeController *self) {
    u32 gameMode;

    ModelRes_LoadPaletteData(((u8 *) self->actor) + 0x1A4, 1, data_0211e0bc, 8, 0, 0);
    gameMode = self->gameMode;
    ((void (*)(void *, s32))(*(u32 *) (gArcadeModes + gameMode * 12)))(self->actor, 1);
    gameMode = self->gameMode;
    ((void (*)(void))(*(u32 *) (data_0211e0c8 + gameMode * 12)))();
    self->demoDrawn = 1;
}
