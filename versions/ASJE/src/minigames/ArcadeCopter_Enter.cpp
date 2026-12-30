/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct St {
    u8 *f0;
    s32 f4;
    s32 f8;
    Fx32 fc;
    Fx32 f10;
    Fx32 f14;
    Fx32 f18;
    u8 pad1c[0x24 - 0x1c];
    Fx32 f24;
    s32 f28;
    u8 pad2c[0x3c - 0x2c];
    s32 f3c;
    u8 pad40[0x48 - 0x40];
    s32 f48;
    s32 f4c;
    s32 f50;
    u8 pad54[0x5c - 0x54];
};

extern "C" {
extern St *gArcadeCopter;
extern void *gArcadeCopterImage;
extern void *data_0213f7dc;
extern s32 data_0213f7e8;
extern GameState *gState;
extern u8 data_02125f6c[];
void *Mem_New(s32 size, s32 a, s32 b);
void *Mem_NewArray(s32 size, s32 a, s32 b);
void Mem_Set(void *p, s32 v, s32 n);
void ModelRes_LoadPaletteData(u8 *p, s32 a, u8 *b, s32 c, s32 d, s32 e);
s32 RomBin_Load(s32 id);

/* Starts the Copter machine machine: allocates state and images, loads tiles 0x1E25, reads the record from
 * State+0x468C and begins at level 1. */
void ArcadeCopter_Enter(u8 *machine) {
    gArcadeCopter = (St *) Mem_New(0x5c, 3, 4);
    Mem_Set(gArcadeCopter, 0, 0x5c);
    gArcadeCopterImage = Mem_NewArray(0x4000, 3, 4);
    Mem_Set(gArcadeCopterImage, 0, 0x4000);
    data_0213f7dc     = Mem_NewArray(0x1000, 3, 4);
    gArcadeCopter->f0 = machine;
    ModelRes_LoadPaletteData(gArcadeCopter->f0 + 0x1a4, 1, data_02125f6c, 8, 0, 0);
    data_0213f7e8      = RomBin_Load(0x1e25);
    gArcadeCopter->f4c = gState->unk_468C;
    gArcadeCopter->f8  = 0;
    gArcadeCopter->f24 = Fx32(0x34000);
    gArcadeCopter->fc  = Fx32(0x34000);
    gArcadeCopter->f10 = Fx32(0x10000);
    gArcadeCopter->f48 = 0;
    gArcadeCopter->f3c = 1;
    gArcadeCopter->f4  = 0;
    gArcadeCopter->f8  = 0;
    gArcadeCopter->f14 = Fx32(0);
    gArcadeCopter->f18 = Fx32(0);
    gArcadeCopter->f50 = 0;
    gArcadeCopter->f28 = -1;
}
}
