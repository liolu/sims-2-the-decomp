/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020dbd5cObj {
    u8 unk_00[0x40];
    s32 unk_40;
    u8 unk_44[8];
    s32 unk_4C;
    u8 unk_50[0x4C];
    s32 unk_9C;
    s32 unk_A0;
    s32 unk_A4;
    s32 unk_A8;
    s32 unk_AC;
    u8 unk_B0[8];
    s32 unk_B8;
    s32 unk_BC;
} Func020dbd5cObj;

/* Gives the Bink file reader its buffer (buffer), its size rounded down to 0x1000 (bufferSize), the file size
 * (fileSize) and the simulated rate (simRate). */
void BinkFile_SetInfo(void *self, s32 buffer, s32 bufferSize, s32 fileSize, s32 simRate) {
    Func020dbd5cObj *io = self;
    s32 rounded;

    io->unk_A4 = buffer;
    io->unk_9C = buffer;
    rounded    = bufferSize & ~0xFFF;
    io->unk_AC = buffer;
    io->unk_A8 = buffer + rounded;
    io->unk_40 = rounded;
    io->unk_A0 = rounded;
    io->unk_4C = 0;
    io->unk_B8 = fileSize;
    io->unk_BC = simRate;
}
