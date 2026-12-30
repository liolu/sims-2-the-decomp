/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gArcadePool;
extern u8 *data_0213e59c;
extern u8 *data_0213e5a0;
extern u8 *data_0213e594;
extern GameState *gState;
extern u8 data_02124cd0;

void *Mem_New(s32, s32, s32);
void *Mem_NewArray(s32, s32, s32);
void Mem_Set(void *, s32, s32);
void ModelRes_LoadPaletteData(u8 *, s32, void *, s32, s32, s32);
void *RomBin_Load(s32);

/* Starts Deluxe Pool on machine machine: allocates state and images, loads tiles 0x9B8, reads the record from
 * State+0x469C and places the character at (48, 56). */
void ArcadePool_Enter(u8 *machine) {
    volatile s32 scratch[8];

    gArcadePool = Mem_New(0x2C, 3, 4);
    Mem_Set(gArcadePool, 0, 0x2C);
    data_0213e59c = Mem_NewArray(0x4000, 3, 4);
    Mem_Set(data_0213e59c, 0, 0x4000);
    data_0213e5a0        = Mem_NewArray(0x1000, 3, 4);
    *(u8 **) gArcadePool = machine;
    ModelRes_LoadPaletteData(*(u8 **) gArcadePool + 0x1A4, 1, &data_02124cd0, 8, 0, 0);
    data_0213e594                            = RomBin_Load(0x9B8);
    ((PoolState *) gArcadePool)->best        = gState->unk_469C;
    ((PoolState *) gArcadePool)->state       = 0;
    scratch[0]                               = 0x30000;
    scratch[4]                               = 0x30000;
    ((PoolState *) gArcadePool)->posX        = 0x30000;
    scratch[1]                               = 0x38000;
    scratch[5]                               = 0x38000;
    ((PoolState *) gArcadePool)->posY        = 0x38000;
    scratch[2]                               = 0;
    scratch[6]                               = 0;
    ((PoolState *) gArcadePool)->velX        = 0;
    scratch[3]                               = 0;
    scratch[7]                               = 0;
    ((PoolState *) gArcadePool)->velY        = 0;
    ((PoolState *) gArcadePool)->timer       = 0;
    ((PoolState *) gArcadePool)->frame       = 0;
    ((PoolState *) gArcadePool)->score       = 0;
    ((PoolState *) gArcadePool)->soundHandle = -1;
}
