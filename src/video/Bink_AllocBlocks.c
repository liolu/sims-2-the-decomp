/* compiler: 1.2/sp3 */
#include "m2c.h"

M2C_UNK Bink_PushMallocCommit(s32);
s32 Bink_PushMallocGetTotal();

typedef struct Func020de85cObj {
    u8 unk_000[0x290];
    s32 unk_290;
} Func020de85cObj;

/* Allocates the structure and all blocks requested earlier in one go, and adds their size to the video memory
 * total (+0x290). */
void Bink_AllocBlocks(Func020de85cObj *bink, s32 size) {
    bink->unk_290 = bink->unk_290 + (size + Bink_PushMallocGetTotal());
    Bink_PushMallocCommit(size);
}
