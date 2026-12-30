/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s8 frame;
    u8 x;
    u8 y;
    u8 pad3[2];
    u8 on;
} Cursor;

typedef struct {
    u8 pad0[4];
    u8 *screen;
    u8 pad8[0x20];
    u32 score;
    u8 pad2C[4];
    Cursor cur[10];
    u8 text0[0x10];
    u8 text1[0x10];
    u8 over;
} Game;

void Mem_Set(void *, s32, s32);
u8 *Text_FormatNumber(s32, u8 *);
void ArcadeMaze_DrawDigit(s32, s32, u8 *, s32);
void ArcadeMaze_DrawSprite16(s32, s32, u8 *, s32);
void ArcadeMaze_UpdateEnemies(void);
void ArcadeMaze_DrawRoom(void);
void ArcadeMaze_DrawPlayerAndHud(void);
void ArcadeMaze_UpdatePlayer(void);
void ModelRes_LoadTextureData(u8 *, s32, u8 *, s32, s32);
extern u8 data_02126134[];
extern u8 data_02126194[];
extern u8 data_021261b4[][5];
extern u8 data_02126228[][32];
extern u8 *gState;
extern u8 *gArcadeMazeImage;
extern Game *gArcadeMaze;

static inline void DrawNumber(u8 x, u8 y, u8 *s, u8 color) {
    s32 c;

    while ((c = *s) != 0) {
        if (c >= '0' && c <= '9') {
            ArcadeMaze_DrawDigit(x, y, data_021261b4[c - '0'], color);
            x += 4;
        }
        s++;
    }
}

/* Computes and draws one frame of the maze game (CArcadeController mode 2), or the demo screen listing points,
 * then uploads it to texture 1 of the machine. */
void ArcadeMaze_Update(void) {
    u8 i;

    Mem_Set(gArcadeMazeImage, 0, 0x1000);
    if (gArcadeMaze->over != 0) {
        if (gArcadeMaze->cur[0].frame == 0) {
            gArcadeMaze->cur[0].frame = 1;
        } else {
            gArcadeMaze->cur[0].frame = 0;
        }
        ArcadeMaze_DrawSprite16(0x28, 0x28, data_02126228[gArcadeMaze->cur[0].frame], 3);
        ArcadeMaze_DrawSprite16(0x28, 0x3C, data_02126194, 2);
        ArcadeMaze_DrawSprite16(0x28, 0x50, data_02126134, 2);
        DrawNumber(0x48, 0x28, Text_FormatNumber(0xA, gArcadeMaze->text0), 2);
        DrawNumber(0x48, 0x3C, Text_FormatNumber(0x96, gArcadeMaze->text0), 2);
        DrawNumber(0x48, 0x50, Text_FormatNumber(0x12C, gArcadeMaze->text1), 2);
    } else {
        ArcadeMaze_UpdatePlayer();
        ArcadeMaze_UpdateEnemies();
        ArcadeMaze_DrawRoom();
        ArcadeMaze_DrawPlayerAndHud();
        for (i = 0; i < 10; i++) {
            if (gArcadeMaze->cur[i].on != 0) {
                ArcadeMaze_DrawSprite16(gArcadeMaze->cur[i].x, gArcadeMaze->cur[i].y, data_02126228[gArcadeMaze->cur[i].frame],
                                        3);
                gArcadeMaze->cur[i].frame++;
                if (gArcadeMaze->cur[i].frame >= 2) {
                    gArcadeMaze->cur[i].frame = 0;
                }
            }
        }
        if (gArcadeMaze->score >= *(u32 *) (gState + 0x468c)) {
            *(u32 *) (gState + 0x468c) = gArcadeMaze->score;
        }
    }
    ModelRes_LoadTextureData(gArcadeMaze->screen + 0x1A4, 1, gArcadeMazeImage, 0x1000, 0);
}
