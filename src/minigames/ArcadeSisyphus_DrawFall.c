/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gArcadeSisyphus;
extern u8 data_02126360;
extern u8 data_0212622c;
extern u8 data_0212624c;
extern u8 data_0212626c;
extern u8 data_02126320;

void ArcadeSisyphus_DrawSprite(u8 a, u8 b, void *c, s32 d);
void ArcadeSisyphus_DrawDigit(u8 a, s32 b, void *c, s32 d);
u8 *Text_FormatNumber(s32 a, void *b);

/* Sisyphus machine, phase 2: draws the boulder rolling back down, the knocked-over character, the scrolling slope,
 * score and record. */
void ArcadeSisyphus_DrawFall(void) {
    s32 k;
    s32 slopeX;
    u8 scoreX;
    s32 ch;
    u8 *scoreText;
    u8 bestX;
    s32 bestCh;
    u8 *bestText;

    ArcadeSisyphus_DrawSprite(0x38, 0x38, (u8 *) &data_02126360 + ((*(SisyphusState **) &gArcadeSisyphus)->animFrame << 5), 2);
    if ((*(SisyphusState **) &gArcadeSisyphus)->slopeSteps != 4) {
        ArcadeSisyphus_DrawSprite(0x28, 0x50,
                                  (u8 *) &data_02126320 + (((*(SisyphusState **) &gArcadeSisyphus)->animFrame % 2) << 5), 1);
    } else {
        ArcadeSisyphus_DrawSprite(0x28, 0x40,
                                  (u8 *) &data_02126320 + (((*(SisyphusState **) &gArcadeSisyphus)->animFrame % 2) << 5), 1);
    }
    k      = 0;
    slopeX = (*(SisyphusState **) &gArcadeSisyphus)->slopeSteps << 4;
    if (slopeX > 0) {
        do {
            ArcadeSisyphus_DrawSprite((u8) k, (u8) (0x80 - slopeX), &data_0212622c, 1);
            k += 0x10;
            slopeX = (*(SisyphusState **) &gArcadeSisyphus)->slopeSteps << 4;
        } while (k < slopeX);
    }
    if (slopeX < 0x80) {
        do {
            ArcadeSisyphus_DrawSprite((u8) slopeX, (u8) (0x80 - slopeX), &data_0212624c, 1);
            slopeX += 0x10;
        } while (slopeX < 0x80);
    }
    scoreText = Text_FormatNumber((*(SisyphusState **) &gArcadeSisyphus)->score, *(u8 **) &gArcadeSisyphus + 0x24);
    ch        = *scoreText;
    scoreX    = 2;
    if (ch != 0) {
        s32 one  = 1;
        s32 five = 5;
        s32 two  = 2;
        do {
            if (ch >= 0x30 && ch <= 0x39) {
                ArcadeSisyphus_DrawDigit(scoreX, two, (u8 *) &data_0212626c + (ch - 0x30) * five, one);
                scoreX += 4;
            }
            scoreText++;
            ch = *scoreText;
        } while (ch != 0);
    }
    bestText = Text_FormatNumber((*(SisyphusState **) &gArcadeSisyphus)->record, *(u8 **) &gArcadeSisyphus + 0x24);
    bestCh   = *bestText;
    bestX    = 0x4b;
    if (bestCh != 0) {
        s32 one  = 1;
        s32 five = 5;
        s32 two  = 2;
        do {
            if (bestCh >= 0x30 && bestCh <= 0x39) {
                ArcadeSisyphus_DrawDigit(bestX, two, (u8 *) &data_0212626c + (bestCh - 0x30) * five, one);
                bestX += 4;
            }
            bestText++;
            bestCh = *bestText;
        } while (bestCh != 0);
    }
}
