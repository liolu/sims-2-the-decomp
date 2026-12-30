/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
/* ArcadeMaze_DrawPlayerAndHud: three digit-table parse loops over strings from Text_FormatNumber */
extern void ArcadeMaze_DrawSprite16();
extern void ArcadeMaze_DrawDigit();
extern u8 *Text_FormatNumber();
extern u8 gArcadeMaze;
extern u8 data_02126580;
extern u8 data_021264ec;
extern u8 data_0212654c;

/* Draws the animated player and its 4 possible shots, then score, best score and number of lives with the small
 * digits. */
void ArcadeMaze_DrawPlayerAndHud(void) {
    u8 digitX2;
    u8 *numberText;
    u8 digitX;
    u8 *scoreText;
    MazeState *maze;
    u8 *shotBase;
    u8 i;
    s32 ch;

    ((u8 *) maze) = *(u8 **) &gArcadeMaze;
    ArcadeMaze_DrawSprite16(maze->playerX, maze->playerY, (u8 *) &data_02126580 + maze->animFrame * 32, 2);
    ((u8 *) maze)   = *(u8 **) &gArcadeMaze;
    maze->animFrame = maze->animFrame + 1;
    ((u8 *) maze)   = *(u8 **) &gArcadeMaze;
    if (maze->animFrame >= 2) {
        maze->animFrame = 0;
    }
    for (i = 0; i < 4; i++) {
        shotBase = *(u8 **) &gArcadeMaze + i * 5;
        if (shotBase[0x13] != 0) {
            ArcadeMaze_DrawSprite16(shotBase[0xf], shotBase[0x10], (u8 *) &data_021264ec, 3);
        }
    }
    ((u8 *) maze) = *(u8 **) &gArcadeMaze;
    scoreText     = Text_FormatNumber(maze->score, (u8 *) maze + 0x6c);
    digitX        = 2;
    ch            = scoreText[0];
    if (ch != 0) {
        do {
            if (ch >= 0x30 && ch <= 0x39) {
                ArcadeMaze_DrawDigit(digitX, 2, (u8 *) &data_0212654c + (ch - 0x30) * 5, 2);
                digitX = digitX + 4;
            }
            scoreText = scoreText + 1;
            ch        = scoreText[0];
        } while (ch != 0);
    }
    ((u8 *) maze) = *(u8 **) &gArcadeMaze;
    numberText    = Text_FormatNumber(maze->best, (u8 *) maze + 0x6c);
    digitX2       = 2;
    ch            = numberText[0];
    if (ch != 0) {
        do {
            if (ch >= 0x30 && ch <= 0x39) {
                ArcadeMaze_DrawDigit(digitX2, 0x20, (u8 *) &data_0212654c + (ch - 0x30) * 5, 2);
                digitX2 = digitX2 + 4;
            }
            numberText = numberText + 1;
            ch         = numberText[0];
        } while (ch != 0);
    }
    ((u8 *) maze) = *(u8 **) &gArcadeMaze;
    numberText    = Text_FormatNumber(maze->lives, (u8 *) maze + 0x7c);
    digitX        = 2;
    ch            = numberText[0];
    if (ch == 0) {
        return;
    }
    do {
        if (ch >= 0x30 && ch <= 0x39) {
            ArcadeMaze_DrawDigit(digitX, 0xe, (u8 *) &data_0212654c + (ch - 0x30) * 5, 2);
            digitX = digitX + 4;
        }
        numberText = numberText + 1;
        ch         = numberText[0];
    } while (ch != 0);
}
