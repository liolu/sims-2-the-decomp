/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern void *Mem_New(s32, s32, s32);
extern void *Mem_NewArray(s32, s32, s32);
extern void Mem_Set(void *, s32, s32);
extern void ArcadeMaze_SpawnRoomEnemies(void);
extern void ModelRes_LoadPaletteData(s32, s32, void *, s32, s32, s32);

typedef struct {
    u8 a, b, c, d, on;
} E;
typedef struct {
    u8 b0;
    u8 pad1[3];
    s32 f4;
    s8 b8;
    u8 b9;
    u8 ba;
    u8 bb;
    u8 bc;
    u8 bd;
    u8 be;
    E e[4];
    s32 f24;
    s32 f28;
    s8 b2c;
    u8 b2d;
    u8 pad2e[0x8c - 0x2e];
    s8 b8c;
    u8 pad8d[3];
} G;
extern G *gArcadeMaze;
extern void *gArcadeMazeImage;
extern u8 data_02126600;
extern GameState *gState;

/* Starts the maze game on machine machine; non-zero isDemo shows the demo screen. Begins with 10 lives and reads
 * the best score from State+0x4684. */
void ArcadeMaze_Enter(s32 machine, s8 isDemo) {
    u8 i;
    gArcadeMaze = Mem_New(0x90, 3, 4);
    Mem_Set(gArcadeMaze, 0, 0x90);
    gArcadeMazeImage = Mem_NewArray(0x1000, 3, 4);
    Mem_Set(gArcadeMazeImage, 0, 0x1000);
    gArcadeMaze->b8c = isDemo;
    gArcadeMaze->f4  = machine;
    ModelRes_LoadPaletteData(gArcadeMaze->f4 + 0x1A4, 1, &data_02126600, 8, 0, 0);
    gArcadeMaze->f24 = 0;
    gArcadeMaze->f28 = (s32) gState->mazeRecord;
    gArcadeMaze->b0  = 0;
    gArcadeMaze->b9  = 0;
    gArcadeMaze->ba  = 0;
    gArcadeMaze->bb  = 0x10;
    gArcadeMaze->bc  = 0x10;
    gArcadeMaze->bd  = 1;
    gArcadeMaze->be  = 0;
    gArcadeMaze->b2c = 10;
    gArcadeMaze->b8  = 0;
    gArcadeMaze->b2d = 0;
    for (i = 0; i < 4; i++) {
        gArcadeMaze->e[i].on = 0;
    }
    ArcadeMaze_SpawnRoomEnemies();
}
