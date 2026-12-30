/* compiler: 1.2/sp3 */
#include "m2c.h"

M2C_UNK BinkFile_Idle(void *);

/* Suspends (bit 0) or resumes (bit 1) the read-ahead of the Bink file; bit 0x80000000 asks for an immediate read.
 * Returns the suspend state. */
s32 BinkFile_BackgroundControl(void *io, s32 flags) {
    if (flags & 1) {
        if (M2C_FIELD(io, s32 *, 0x50) == 0) {
            M2C_FIELD(io, s32 *, 0x50) = 1;
        }
    } else if (flags & 2) {
        if (M2C_FIELD(io, s32 *, 0x50) == 1) {
            M2C_FIELD(io, s32 *, 0x50) = 0;
        }
        if (flags & 0x80000000) {
            BinkFile_Idle(io);
        }
    }
    return M2C_FIELD(io, s32 *, 0x50);
}
