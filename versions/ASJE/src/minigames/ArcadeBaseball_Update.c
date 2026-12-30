/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern M2C_UNK gArcadeBaseball;
extern M2C_UNK gArcadeBaseballImage;
extern u8 data_02124d94;
extern u8 data_02124da4;
void Mem_Set(s32, s32, s32);
void ArcadeBaseball_UpdateGauge(void);
void ArcadeBaseball_UpdateBall(void);
void ArcadeBaseball_DrawField(void);
void ArcadeBaseball_DrawSprite8(s32, s32, void *, s32);
u8 *Text_FormatNumber(s32, void *);
void ArcadeBaseball_DrawDigit(s32, s32, void *, s32);
void ArcadeBaseball_DrawGauge(void);
void ModelRes_LoadTextureData(void *, s32, s32, s32, s32);

/* One Baseball arcade frame: gauge, ball, field and distance reached in pixels, then upload to texture 1 of the
 * machine. */
void ArcadeBaseball_Update(void) {
    volatile s32 tmp[2];
    u8 *game;
    s32 digitX;
    u8 *digit;
    s32 digitY;
    enum {
        Z0 = 0
    } z;
    s32 c;

    Mem_Set(*(s32 *) &gArcadeBaseballImage, 0, 0x1000);
    ArcadeBaseball_UpdateGauge();
    ArcadeBaseball_UpdateBall();
    ArcadeBaseball_DrawField();
    game = *(u8 **) &gArcadeBaseball;
    if (game[0x28] >= 2) {
        z      = Z0;
        tmp[0] = z;
        tmp[1] = z;
        if (*(s32 *) (game + 0x10) > z) {
            ArcadeBaseball_DrawSprite8((*(s32 *) (game + 0xC) >> 12) - (*(s32 *) (game + 0x20) >> 12) & 0xFF,
                                       (*(s32 *) (game + 0x10) >> 12) & 0xFF, &data_02124d94, 2);
        }
    }
    game   = *(u8 **) &gArcadeBaseball;
    digit  = Text_FormatNumber(*(s32 *) (game + 0xC) >> 12, game + 0x44);
    digitX = 2;
    if (*digit != 0) {
        digitY = 2;
        do {
            c = *digit;
            if (c >= 0x30 && c <= 0x39) {
                ArcadeBaseball_DrawDigit(digitX, digitY, &data_02124da4 + (c - 0x30) * 5, 1);
                digitX = (digitX + 4) & 0xFF;
            }
            digit++;
        } while (*digit != 0);
    }
    ArcadeBaseball_DrawGauge();
    game = *(u8 **) &gArcadeBaseball;
    ModelRes_LoadTextureData(*(u8 **) game + 0x1A4, 1, *(s32 *) &gArcadeBaseballImage, 0x1000, 0);
}
