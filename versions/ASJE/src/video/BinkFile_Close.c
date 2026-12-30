/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct {
    u8 pad[0x54];
    u8 f54[0xb0 - 0x54];
    void *volatile fb0;
} S;

s32 FS_CloseFile(void *);

/* Closes the Bink video file, unless it was provided already open by the caller. */
void BinkFile_Close(S *io) {
    void *p;
    if (io->fb0 != NULL) {
        return;
    }
    p = io->fb0 ? io->fb0 : io->f54;
    FS_CloseFile(p);
}
