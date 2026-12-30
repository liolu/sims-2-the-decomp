/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

s32 FS_SeekFile(void *, M2C_UNK, M2C_UNK);
s32 FS_OpenFile(void *, void *);
struct P2 {
    s32 a;
    s32 b;
};
s32 FS_OpenFileFast(void *, struct P2);
M2C_UNK FS_InitFile(void *);
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);
extern M2C_UNK BinkFile_BackgroundControl;
extern M2C_UNK BinkFile_Idle;
extern M2C_UNK BinkFile_Close;
extern M2C_UNK BinkFile_SetInfo;
extern M2C_UNK BinkFile_GetBufferSize;
extern M2C_UNK BinkFile_ReadFrame;
extern M2C_UNK BinkFile_ReadHeader;

/* Opens the source of a Bink video into input structure io: path, file id or already open file depending on flags
 * openFlags. Returns 1 on success. */
s32 BinkFile_Open(void *io, void *arg1, s32 openFlags) {
    memset(io, 0, 0x144);
    if ((openFlags & 0x04800000) == 0x04800000) {
        FS_InitFile(io + 0x54);
        if (FS_OpenFileFast(io + 0x54, *(struct P2 *) arg1) == 0) {
            return 0;
        }
    } else if ((openFlags & 0x800000) != 0) {
        M2C_FIELD(io, void **, 0xB0) = arg1;
        M2C_FIELD(io, s32 *, 0xB4)   = FS_SeekFile(*(void *volatile *) ((u8 *) io + 0xB0), 0, 1);
    } else {
        FS_InitFile(io + 0x54);
        if (FS_OpenFile(io + 0x54, arg1) == 0) {
            return 0;
        }
    }
    M2C_FIELD(io, M2C_UNK **, 0)    = &BinkFile_ReadHeader;
    M2C_FIELD(io, M2C_UNK **, 4)    = &BinkFile_ReadFrame;
    M2C_FIELD(io, M2C_UNK **, 8)    = &BinkFile_GetBufferSize;
    M2C_FIELD(io, M2C_UNK **, 0xC)  = &BinkFile_SetInfo;
    M2C_FIELD(io, M2C_UNK **, 0x10) = &BinkFile_Idle;
    M2C_FIELD(io, M2C_UNK **, 0x14) = &BinkFile_Close;
    M2C_FIELD(io, M2C_UNK **, 0x18) = &BinkFile_BackgroundControl;
    return 1;
}
