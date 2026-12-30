/* compiler: 1.2/sp3 */
#include "m2c.h"

M2C_UNK Bink_PushMallocCommit(s32);
s32 Bink_PushMallocGetTotal();

/* Allocates the structure and all blocks requested earlier in one go, and adds their size to the video memory
 * total (+0x290). */
void Bink_AllocBlocks(void *bink, s32 size) {
    M2C_FIELD(bink, s32 *, 0x290) = (s32) (M2C_FIELD(bink, s32 *, 0x290) + (size + Bink_PushMallocGetTotal()));
    Bink_PushMallocCommit(size);
}
