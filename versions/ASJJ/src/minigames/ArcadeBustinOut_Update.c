/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad0[0x80];
    u32 v80;
    u32 v84;
    s16 v88;
    s16 pad8a;
    s16 v8c;
    s16 v8e;
    u8 pad90[4];
    u8 *v94;
    u8 v98;
    u8 v99[1];
} Ctx;

void Mem_Set(s32, s32, s32);
u8 *Text_FormatNumber(u32, u8 *);
void ArcadeBustinOut_DrawDigit(s32, s32, u8 *, s32);
void ArcadeBustinOut_DrawSprite(s32, s32, u8 *, s32);
void ArcadeBustinOut_UpdateBall(void);
void ArcadeBustinOut_UpdatePaddle(void);
void ArcadeBustinOut_DrawBricks(void);
s32 ModelRes_LoadTextureData(u8 *, s32, s32, s32, u8);
extern u8 data_02124668[];
extern u8 data_02124678[];
extern u8 data_02124688[][5];
extern u8 *gState;
extern s32 gArcadeBustinOutImage;
extern Ctx *gArcadeBustinOut;

/* One Bustin' Out frame: paddle, ball, bricks, score and record (State+0x4690, unchanged in demo mode), then
 * uploads the image to the machine texture. */
void ArcadeBustinOut_Update(void) {
    u8 bestX;
    u8 *bestText;
    u8 scoreX;
    u8 *scoreText;
    s32 ch;

    Mem_Set(gArcadeBustinOutImage, 0, 0x1000);
    ArcadeBustinOut_UpdatePaddle();
    ArcadeBustinOut_UpdateBall();
    ArcadeBustinOut_DrawBricks();
    ArcadeBustinOut_DrawSprite((u8) gArcadeBustinOut->v88, 0x74, data_02124668, 1);
    scoreText = Text_FormatNumber(gArcadeBustinOut->v80, gArcadeBustinOut->v99);
    scoreX    = 2;
    for (ch = *scoreText; ch != 0; ch = *++scoreText) {
        if (ch >= '0' && ch <= '9') {
            ArcadeBustinOut_DrawDigit(scoreX, 2, data_02124688[ch - '0'], 1);
            scoreX += 4;
        }
    }
    bestText = Text_FormatNumber(gArcadeBustinOut->v84, gArcadeBustinOut->v99);
    bestX    = 0x20;
    for (ch = *bestText; ch != 0; ch = *++bestText) {
        if (ch >= '0' && ch <= '9') {
            ArcadeBustinOut_DrawDigit(bestX, 2, data_02124688[ch - '0'], 1);
            bestX += 4;
        }
    }
    ArcadeBustinOut_DrawSprite((u8) gArcadeBustinOut->v8c, (u8) gArcadeBustinOut->v8e, data_02124678, 3);
    if (gArcadeBustinOut->v98 == 0) {
        if (gArcadeBustinOut->v84 >= *(u32 *) (gState + 0x4690)) {
            *(u32 *) (gState + 0x4690) = gArcadeBustinOut->v84;
        }
    }
    ModelRes_LoadTextureData(gArcadeBustinOut->v94 + 0x1a4, 1, gArcadeBustinOutImage, 0x1000, 0);
}
