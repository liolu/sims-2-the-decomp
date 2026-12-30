/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK ArcadeBustinOut_DrawSprite(u8, u8, u8 *, u8);
M2C_UNK ArcadeBustinOut_LoadWall(void);
extern u8 *gArcadeBustinOut;
extern u8 data_02124b2c;

/* Bustin' Out: draws the remaining bricks; when none is left, resets the ball, loads a new wall and awards 25
 * points (not in demo mode). */
void ArcadeBustinOut_DrawBricks(void) {
    s32 bricksLeft;
    u8 j;
    u8 i;
    u8 *brick;
    u8 *column;

    bricksLeft = 0;
    for (j = 0; j < 8; j++) {
        for (i = 0; i < 4; i++) {
            u32 brickOffset = i << 2;
            column          = (u8 *) ((j << 4) + (u32) gArcadeBustinOut);
            brick           = column + (i << 2);
            if (brick[3] != 0) {
                bricksLeft = 1;
                ArcadeBustinOut_DrawSprite(*(u8 *) (brickOffset + (u32) column), brick[1], &data_02124b2c, brick[2]);
            }
        }
    }
    if (bricksLeft != 0) {
        return;
    }
    ((BustinOutState *) gArcadeBustinOut)->ballX      = 0x3C;
    ((BustinOutState *) gArcadeBustinOut)->ballY      = 0x70;
    ((BustinOutState *) gArcadeBustinOut)->ballSpeedX = 0;
    ((BustinOutState *) gArcadeBustinOut)->ballSpeedY = 0;
    ((BustinOutState *) gArcadeBustinOut)->ballHeld   = 1;
    ArcadeBustinOut_LoadWall();
    if (((BustinOutState *) gArcadeBustinOut)->isDemo != 0) {
        return;
    }
    {
        u32 score;
        ((BustinOutState *) gArcadeBustinOut)->score = ((BustinOutState *) gArcadeBustinOut)->score + 0x19;
        score                                        = (u32) ((BustinOutState *) gArcadeBustinOut)->score;
        if (score >= ((BustinOutState *) gArcadeBustinOut)->record) {
            ((BustinOutState *) gArcadeBustinOut)->record = score;
        }
    }
}
