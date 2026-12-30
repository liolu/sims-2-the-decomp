/* compiler: 1.2/sp3 */
#include "m2c.h"
s32 radmalloc(s32);
extern s32 data_02142f74;
extern u32 data_02142f78;
extern s32 **data_02138924;
extern s32 *data_02138920;

/* Allocates in one block baseSize bytes plus all the areas recorded beforehand, then writes the address of each
 * into its pointer. Returns the block or 0. */
s32 Bink_PushMallocCommit(s32 baseSize) {
    u32 i;
    s32 memory;
    s32 cursor;
    baseSize      = (baseSize + 0x1F) & ~0x1F;
    memory        = radmalloc(data_02142f74 + baseSize);
    i             = 0;
    data_02142f74 = i;
    if (memory != 0) {
        cursor = memory + baseSize;
        for (; i < data_02142f78; i++) {
            *data_02138924[i] = cursor;
            cursor += data_02138920[i];
        }
    }
    data_02142f78 = 0;
    return memory;
}
