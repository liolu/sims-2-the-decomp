/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s16 x;
    s16 y;
    u8 act;
    u8 pad;
} Ent;

typedef struct {
    u8 *obj;
    s16 px;
    s16 pv;
    s16 cnt;
    Ent e[16];
    s16 pad6a;
    s16 g6c;
    s16 g6e;
    s16 g70;
    s32 s74;
    s32 s78;
    s32 s7c;
    s32 s80;
    s32 s84;
    u8 text[0x10];
    u8 f98;
} G;

void Mem_Set(void *, s32, s32);
u8 *Text_FormatNumber(s32, u8 *);
void ArcadePie_DrawDigit(u8, u8, u8 *, u8);
void ArcadePie_DrawSprite(u8, u8, u16 *, u8);
void ArcadePie_UpdatePies(void);
void ArcadePie_UpdateCatcher(void);
void ModelRes_LoadTextureData(u8 *, s32, u8 *, s32, s32);
extern u16 data_02124b98[];
extern u8 data_02124bb8[][5];
extern u16 data_02124bec[];
extern u16 data_02124c0c[];
extern u16 data_02124c2c[];
extern u16 data_02124c4c[];
extern u16 data_02124c6c[];
extern u16 data_02124c8c[];
extern u16 data_02124cac[];
extern u16 data_02124ccc[];
extern u8 *gState;
extern u8 *gArcadePieImage;
extern G *gArcadePie;

/* One Pie Factory frame: pies, trays, brick wall, baker, score and record (State+0x469C), then uploads the image
 * to the machine texture. */
void ArcadePie_Update(void) {
    u8 i;
    u8 j;
    u8 k;
    u8 trayIndex;
    u8 scoreX;
    u8 *scoreText;
    u8 bestX;
    u8 *bestText;
    s32 ch;

    Mem_Set(gArcadePieImage, 0, 0x1000);
    ArcadePie_UpdatePies();
    ArcadePie_UpdateCatcher();
    for (i = 0; i < 8; i++) {
        for (j = 2; j < 8; j++) {
            ArcadePie_DrawSprite(i * 16, j * 16, data_02124b98, 1);
        }
    }
    ArcadePie_DrawSprite(gArcadePie->px, 0x10, data_02124bec, 2);
    ArcadePie_DrawSprite(gArcadePie->px, 0x10, data_02124c0c, 3);
    for (k = 0; k < 16; k++) {
        if (gArcadePie->e[k].act != 0) {
            if (gArcadePie->s78 > 0) {
                ArcadePie_DrawSprite(gArcadePie->e[k].x, gArcadePie->e[k].y, data_02124c6c, 3);
                ArcadePie_DrawSprite(gArcadePie->e[k].x, gArcadePie->e[k].y, data_02124c8c, 2);
            } else {
                ArcadePie_DrawSprite(gArcadePie->e[k].x, gArcadePie->e[k].y, data_02124c2c, 3);
                ArcadePie_DrawSprite(gArcadePie->e[k].x, gArcadePie->e[k].y, data_02124c4c, 2);
            }
        }
    }
    for (trayIndex = 0; trayIndex < gArcadePie->g70; trayIndex++) {
        ArcadePie_DrawSprite(gArcadePie->g6c, trayIndex * 8 + 0x60, data_02124cac, 2);
        ArcadePie_DrawSprite(gArcadePie->g6c, trayIndex * 8 + 0x60, data_02124ccc, 0);
    }
    scoreText = Text_FormatNumber(gArcadePie->s74, gArcadePie->text);
    scoreX    = 2;
    for (ch = *scoreText; ch != 0; ch = *++scoreText) {
        if (ch >= '0' && ch <= '9') {
            ArcadePie_DrawDigit(scoreX, 2, data_02124bb8[ch - '0'], 2);
            scoreX += 4;
        }
    }
    bestText = Text_FormatNumber(gArcadePie->s84, gArcadePie->text);
    bestX    = 0x40;
    for (ch = *bestText; ch != 0; ch = *++bestText) {
        if (ch >= '0' && ch <= '9') {
            ArcadePie_DrawDigit(bestX, 2, data_02124bb8[ch - '0'], 2);
            bestX += 4;
        }
    }
    if (gArcadePie->s84 >= *(s32 *) (gState + 0x469c)) {
        *(s32 *) (gState + 0x469c) = gArcadePie->s84;
    }
    ModelRes_LoadTextureData(gArcadePie->obj + 0x1a4, 1, gArcadePieImage, 0x1000, 0);
}
