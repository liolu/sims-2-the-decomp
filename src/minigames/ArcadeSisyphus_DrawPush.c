/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u8 b[32];
} E32;
typedef struct {
    u8 b[5];
} E5;

u8 *Text_FormatNumber(s32, u8 *);
void ArcadeSisyphus_DrawDigit(s32, s32, E5 *, s32);
void ArcadeSisyphus_DrawSprite(s32, s32, void *, s32);
extern u8 data_0212624c[];
extern E5 data_0212626c[];
extern E32 data_021262a0[];
extern E32 data_021262e0[];
extern E32 data_02126320[];
extern E32 data_02126360[];
extern E32 data_021263e0[];
extern E32 data_021265c0[];
extern SisyphusState *gArcadeSisyphus;

/* Sisyphus machine, phase 1: draws the boulder pushed up the slope, the character according to the time since the
 * last press, the momentum gauge, score and record. */
void ArcadeSisyphus_DrawPush(void) {
    u8 scoreX;
    s32 i;
    s32 ch;
    u8 *scoreText;
    u8 bestX;
    s32 bestCh;
    u8 *bestText;

    if (gArcadeSisyphus->framesSincePress < 10) {
        ArcadeSisyphus_DrawSprite(0x38, 0x38, &data_02126360[gArcadeSisyphus->animFrame], 2);
        ArcadeSisyphus_DrawSprite(0x2C, 0x44, &data_021262a0[gArcadeSisyphus->animFrame % 2], 1);
    } else if (gArcadeSisyphus->framesSincePress < 20) {
        ArcadeSisyphus_DrawSprite(0x38, 0x38, &data_02126360[0], 2);
        ArcadeSisyphus_DrawSprite(0x28, 0x4C, &data_021262e0[gArcadeSisyphus->animFrame % 2], 1);
    } else if (gArcadeSisyphus->framesSincePress >= 20) {
        ArcadeSisyphus_DrawSprite(0x38, 0x38, &data_02126360[3 - gArcadeSisyphus->animFrame], 2);
        ArcadeSisyphus_DrawSprite(0x28, 0x50, &data_02126320[gArcadeSisyphus->animFrame % 2], 1);
    }
    for (i = 0; i < 0x80; i += 0x10) {
        ArcadeSisyphus_DrawSprite((u8) i, (u8) (0x80 - i), data_0212624c, 1);
    }
    if (gArcadeSisyphus->momentum >= 0x10) {
        ArcadeSisyphus_DrawSprite(0x10, 0xA, data_021265c0, 3);
        ArcadeSisyphus_DrawSprite(0x1F, 0xA, &data_021263e0[gArcadeSisyphus->momentum - 0x10], 3);
    } else {
        ArcadeSisyphus_DrawSprite(0xF, 0xA, &data_021263e0[gArcadeSisyphus->momentum], 3);
    }
    scoreText = Text_FormatNumber(gArcadeSisyphus->score, (u8 *) gArcadeSisyphus + 0x24);
    ch        = *scoreText;
    scoreX    = 2;
    if (ch != 0) {
        do {
            if (ch >= 0x30 && ch <= 0x39) {
                ArcadeSisyphus_DrawDigit(scoreX, 2, &data_0212626c[ch - 0x30], 1);
                scoreX = scoreX + 4;
            }
            ch = *++scoreText;
        } while (ch != 0);
    }
    bestText = Text_FormatNumber(gArcadeSisyphus->record, (u8 *) gArcadeSisyphus + 0x24);
    bestX    = 0x4B;
    bestCh   = *bestText;
    if (bestCh == 0) {
        return;
    }
    do {
        if (bestCh >= 0x30 && bestCh <= 0x39) {
            ArcadeSisyphus_DrawDigit(bestX, 2, &data_0212626c[bestCh - 0x30], 1);
            bestX = bestX + 4;
        }
        bestCh = *++bestText;
    } while (bestCh != 0);
}
