/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Func020dbd1cObj {
    u8 unk_00[0x54];
    u8 unk_54[0x5C];
    // volatile: user file handle, reread on every use here and in BinkFile_Idle / BinkFile_ReadFrame
    void *volatile unk_B0;
} Func020dbd1cObj;

s32 FS_CloseFile(void *);

/* Closes the Bink video file, unless it was provided already open by the caller. */
void BinkFile_Close(Func020dbd1cObj *io) {
    if (io->unk_B0 != NULL) {
        return;
    }
    FS_CloseFile(io->unk_B0 != NULL ? io->unk_B0 : io->unk_54);
}
