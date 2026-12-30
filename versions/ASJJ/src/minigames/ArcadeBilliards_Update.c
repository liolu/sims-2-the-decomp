/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *gArcadeBilliardsImage;
extern u8 data_021256d0[4][2];
extern u8 gBilliardsPockets[6][2];
extern u16 data_02125734[];
extern u16 data_021256f4[];
extern u8 *gState;
extern u8 **gArcadeBilliards;
extern u8 data_02125754[10][5];

void Mem_Set(void *, s32, s32);
void ArcadeBilliards_DrawLine(s32, s32, s32, s32, u8);
void ArcadeBilliards_DrawSprite(s32, s32, u16 *, s32);
void ArcadeBilliards_UpdateCue(void);
void ArcadeBilliards_UpdateBalls(void);
u8 *Text_FormatNumber(u32, u8 *);
void ArcadeBilliards_DrawDigit(s32, s32, u8 *, s32);
s32 ModelRes_LoadTextureData(u8 *, s32, u8 *, s32, u8);

/* One Billiards arcade frame: table, pockets, cue, balls, score and record (gState +0x46A0), then upload to
 * texture 1 of the machine. */
void ArcadeBilliards_Update(void) {
    u8 numberText[16];
    s32 j;
    s32 y;
    s32 x;
    s32 i;
    u8 scoreX;
    u8 *scoreText;
    u8 recordX;
    u8 *recordText;
    s32 c;
    s32 c2;
    Mem_Set(gArcadeBilliardsImage, 0, 0x1000);
    for (i = 0; i < 4; i++) {
        ArcadeBilliards_DrawLine(data_021256d0[i][0], data_021256d0[i][1], data_021256d0[(i + 1) & 3][0],
                                 data_021256d0[(i + 1) & 3][1], 2);
    }
    for (j = 0; j < 6; j++) {
        y = gBilliardsPockets[j][1];
        x = gBilliardsPockets[j][0];
        ArcadeBilliards_DrawSprite(x, y, data_02125734, 2);
        ArcadeBilliards_DrawSprite(x, y, data_021256f4, 0);
    }
    ArcadeBilliards_UpdateCue();
    ArcadeBilliards_UpdateBalls();
    if (*(u32 *) (gArcadeBilliards + 0xb0 / 4) > *(u32 *) (gState + 0x46a0)) {
        *(u32 *) (gState + 0x46a0) = *(u32 *) (gArcadeBilliards + 0xb0 / 4);
    }
    scoreText = Text_FormatNumber(*(u32 *) (gArcadeBilliards + 0xb0 / 4), numberText);
    scoreX    = 0x20;
    for (c = *scoreText; c != 0; c = *++scoreText) {
        if (c >= '0' && c <= '9') {
            ArcadeBilliards_DrawDigit(scoreX, 2, data_02125754[c - '0'], 1);
            scoreX += 4;
        }
    }
    recordText = Text_FormatNumber(*(u32 *) (gState + 0x46a0), numberText);
    recordX    = 0x4c;
    for (c2 = *recordText; c2 != 0; c2 = *++recordText) {
        if (c2 >= '0' && c2 <= '9') {
            ArcadeBilliards_DrawDigit(recordX, 2, data_02125754[c2 - '0'], 1);
            recordX += 4;
        }
    }
    ModelRes_LoadTextureData(*gArcadeBilliards + 0x1a4, 1, gArcadeBilliardsImage, 0x1000, 0);
}
