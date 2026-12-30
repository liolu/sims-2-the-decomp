/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Bink Bink;

Bink *BinkOpen(const char *name, u32 flags);

/* Opens a Bink video from a NitroFS file id (fileId) instead of a path; flags = flags. Returns the Bink structure
 * or 0. */
Bink *BinkOpen_FromFileId(const char *fileId, u32 flags) {
    return BinkOpen(fileId, flags | 0x4800000);
}
