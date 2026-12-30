/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Set(s32, M2C_UNK, M2C_UNK);
M2C_UNK ArcadeSisyphus_DrawFall();
M2C_UNK ArcadeSisyphus_DrawApproach();
M2C_UNK ArcadeSisyphus_DrawPush();
M2C_UNK ArcadeSisyphus_UpdatePush();
M2C_UNK ModelRes_LoadTextureData(s32, M2C_UNK, s32, M2C_UNK, s32);
extern GameState *gState;
extern SisyphusState *gArcadeSisyphus;
extern s32 gArcadeSisyphusImage;

/* One Sisyphus frame: phases 0 approach, 1 push, 2 fall; keeps the record in State+0x4690 except in demo mode,
 * then uploads the texture. */
void ArcadeSisyphus_Update(void) {
    s32 animFrame;
    s32 phase;
    s32 newPhase;
    s32 score;

    Mem_Set(gArcadeSisyphusImage, 0, 0x1000);
    gArcadeSisyphus->prevPhase = gArcadeSisyphus->phase;
    phase                      = gArcadeSisyphus->phase;
    switch (phase) {                              /* switch 1; irregular */
        case 0:                                         /* switch 1 */
            gArcadeSisyphus->countdown = (s32) (gArcadeSisyphus->countdown - 1);
            if (gArcadeSisyphus->countdown <= 0) {
                gArcadeSisyphus->countdown = gArcadeSisyphus->countdownDelay;
                gArcadeSisyphus->animFrame = (s32) (gArcadeSisyphus->animFrame + 1);
                if (gArcadeSisyphus->animFrame >= 4) {
                    gArcadeSisyphus->animFrame = 0;
                }
                gArcadeSisyphus->slopeSteps = (s32) (gArcadeSisyphus->slopeSteps - 1);
                if (gArcadeSisyphus->slopeSteps <= 0) {
                    gArcadeSisyphus->phase = 1;
                }
            }
            ArcadeSisyphus_DrawApproach();
            break;
        case 1:                                         /* switch 1 */
            ArcadeSisyphus_UpdatePush();
            ArcadeSisyphus_DrawPush();
            break;
        case 2:                                         /* switch 1 */
            gArcadeSisyphus->countdown = (s32) (gArcadeSisyphus->countdown - 1);
            if (gArcadeSisyphus->countdown <= 0) {
                gArcadeSisyphus->countdown  = gArcadeSisyphus->countdownDelay;
                gArcadeSisyphus->slopeSteps = (s32) (gArcadeSisyphus->slopeSteps + 1);
                gArcadeSisyphus->animFrame  = (s32) (gArcadeSisyphus->animFrame - 1);
                animFrame                   = gArcadeSisyphus->animFrame;
                if ((animFrame >= 4) || (animFrame < 0)) {
                    gArcadeSisyphus->animFrame = 3;
                }
                if (gArcadeSisyphus->slopeSteps >= 4) {
                    gArcadeSisyphus->phase = 0;
                }
            }
            ArcadeSisyphus_DrawFall();
            break;
    }
    newPhase = gArcadeSisyphus->phase;
    if (gArcadeSisyphus->prevPhase != newPhase) {
        switch (newPhase) {                          /* switch 2; irregular */
            case 0:                                     /* switch 2 */
                gArcadeSisyphus->slopeSteps     = 4;
                gArcadeSisyphus->countdownDelay = 0xA;
                gArcadeSisyphus->countdown      = gArcadeSisyphus->countdownDelay;
                gArcadeSisyphus->animFrame      = 0;
                break;
            case 1:                                     /* switch 2 */
                gArcadeSisyphus->momentum         = 0x10;
                gArcadeSisyphus->speedupCount     = 0;
                gArcadeSisyphus->countdownDelay   = 5;
                gArcadeSisyphus->countdown        = gArcadeSisyphus->countdownDelay;
                gArcadeSisyphus->speedupLimit     = 1;
                gArcadeSisyphus->score            = 0;
                gArcadeSisyphus->framesSincePress = 0xA;
                break;
            case 2:                                     /* switch 2 */
                gArcadeSisyphus->slopeSteps     = 0;
                gArcadeSisyphus->countdownDelay = 2;
                gArcadeSisyphus->countdown      = gArcadeSisyphus->countdownDelay;
                break;
        }
    }
    if (gArcadeSisyphus->isDemo == 0) {
        s32 *p = (s32 *) &gState->unk_4690;
        score  = gArcadeSisyphus->record;
        if (score >= *p) {
            *p = score;
        }
    }
    ModelRes_LoadTextureData(gArcadeSisyphus->machine + 0x1A4, 1, gArcadeSisyphusImage, 0x1000, 0);
}
