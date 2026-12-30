/* compiler: 1.2/sp3 */
#include "globals.h"
#include "m2c.h"

typedef struct Func020dbb68Sub {
    u8 unk_00[0x40];
    // volatile: stream fill position, shared with the reader side (BinkFile_ReadHeader rereads it too)
    volatile u32 unk_40;
    u8 unk_44[0x8];
    // volatile: free ring space, raised by the consumer while this producer runs
    volatile u32 unk_4C;
    u32 unk_50;
    u32 unk_54;
    u32 unk_58;
} Func020dbb68Sub;

typedef struct Func020dbb68Obj {
    u8 unk_00[0x20];
    // volatile: end-of-stream flag, polled by the consumer
    volatile s32 unk_20;
    s32 unk_24;
    u32 unk_28;
    // volatile: set by another thread; sampled before and after the read and compared
    volatile s32 unk_2C;
    s32 unk_30;
    u8 unk_34[0x4];
    s32 unk_38;
    s32 unk_3C;
    u8 unk_40[0x4];
    u32 unk_44;
    u32 unk_48;
    // volatile: buffered byte count, drained by the consumer (reread right after the store)
    volatile u32 unk_4C;
    s32 unk_50;
    Func020dbb68Sub unk_54;
    // volatile: user file handle, reread on every use here and in BinkFile_Open/BinkFile_Close/BinkFile_ReadHeader
    void *volatile unk_B0;
    u8 unk_B4[0x4];
    // volatile: stream length, set by BinkFile_SetInfo from another context
    volatile u32 unk_B8;
    s32 unk_BC;
} Func020dbb68Obj;

u32 RADTimerRead(void);
u32 FS_ReadFile(void *, u32, u32);
void BinkFile_SimulateSpeed(Func020dbb68Obj *, u32, u32);

/* Reads ahead a 0x1000-byte block of the video into the ring buffer if there is room. Returns the number of bytes
 * read. */
u32 BinkFile_Idle(Func020dbb68Obj *io) {
    u32 bytesRead;
    u32 startTime;
    s32 wasBusy;
    u32 fileLeft;
    s32 elapsed;
    Func020dbb68Sub *s;
    Func020dbb68Sub *s2;

    wasBusy   = io->unk_2C;
    bytesRead = 0;

    if (io->unk_20 != 0) {
        return bytesRead;
    }
    if (io->unk_50 != 0) {
        return bytesRead;
    }
    data_02142d90++;
    fileLeft = io->unk_B8 - io->unk_54.unk_40;
    if (io->unk_54.unk_4C >= 0x1000 && fileLeft >= 0x1000) {
        startTime  = RADTimerRead();
        io->unk_24 = 1;
        bytesRead  = FS_ReadFile(io->unk_B0 != NULL ? io->unk_B0 : &io->unk_54, io->unk_54.unk_58, 0x1000);
        io->unk_24 = 0;
        if (bytesRead < 0x1000) {
            io->unk_20 = 1;
        }
        io->unk_28 += bytesRead;
        s = (Func020dbb68Sub *) (void *) &io->unk_54;
        s->unk_40 += bytesRead;
        s->unk_58 += bytesRead;
        if (io->unk_54.unk_58 >= io->unk_54.unk_54) {
            io->unk_54.unk_58 = io->unk_54.unk_50;
        }
        s2 = (Func020dbb68Sub *) (void *) &io->unk_54;
        s2->unk_4C -= bytesRead;
        io->unk_4C += bytesRead;
        if (io->unk_4C > io->unk_44) {
            io->unk_44 = io->unk_4C;
        }
        if (io->unk_BC != 0) {
            BinkFile_SimulateSpeed(io, bytesRead, startTime);
        }
        elapsed = RADTimerRead() - startTime;
        io->unk_30 += elapsed;
        if (wasBusy != 0 || io->unk_2C != 0) {
            io->unk_3C += elapsed;
        } else {
            io->unk_38 += elapsed;
        }
    } else {
        io->unk_48 = io->unk_4C;
    }
    data_02142d90--;
    return bytesRead;
}
