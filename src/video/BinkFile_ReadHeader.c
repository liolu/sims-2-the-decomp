/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Func020dc120Sub {
    u8 unk_00[0x40];
    // volatile: stream fill position, shared with the producer side (BinkFile_ReadFrame)
    volatile s32 unk_40;
    // volatile: stream read position, reread right after the store
    volatile s32 unk_44;
} Func020dc120Sub;

typedef struct Func020dc120Obj {
    u8 unk_00[0x20];
    s32 unk_20;
    u8 unk_24[0x1C];
    // volatile: ring size, reread for the clamp
    volatile u32 unk_40;
    u32 unk_44;
    u32 unk_48;
    u8 unk_4C[8];
    Func020dc120Sub unk_54;
    u8 unk_9C[0x14];
    // volatile: user file handle, reread on every use (see BinkFile_Idle)
    void *volatile unk_B0;
    // volatile: file base offset, set by BinkFile_Open
    volatile s32 unk_B4;
    // volatile: stream length, set by BinkFile_SetInfo from another context
    volatile s32 unk_B8;
} Func020dc120Obj;

void FS_SeekFile(void *, s32, s32);
s32 FS_ReadFile(void *, s32, s32);

/* Reads part of the video header: filePos = position or -1 to continue, dest = destination, byteCount = size;
 * flags an error if the read is incomplete. */
s32 BinkFile_ReadHeader(u8 *self, s32 filePos, s32 dest, s32 byteCount) {
    Func020dc120Obj *io = (Func020dc120Obj *) self;
    s32 bytesRead;
    u32 d;
    Func020dc120Sub *s;

    if (filePos != -1 && io->unk_54.unk_40 != filePos) {
        FS_SeekFile(io->unk_B0 != 0 ? io->unk_B0 : &io->unk_54, filePos + io->unk_B4, 0);
        io->unk_54.unk_40 = filePos;
    }
    bytesRead = FS_ReadFile(io->unk_B0 != 0 ? io->unk_B0 : &io->unk_54, dest, byteCount);
    if (bytesRead != byteCount) {
        io->unk_20 = 1;
    }
    s = (Func020dc120Sub *) (void *) &io->unk_54;
    s->unk_40 += bytesRead;
    io->unk_54.unk_44 = io->unk_54.unk_40;
    d                 = io->unk_B8 - io->unk_54.unk_44;
    if (d >= io->unk_40) {
        d = io->unk_40;
    }
    io->unk_48 = d;
    return bytesRead;
}
