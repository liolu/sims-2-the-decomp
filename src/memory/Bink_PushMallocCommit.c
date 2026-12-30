/* compiler: 1.2/sp3 */
#include "m2c.h"
s32 radmalloc(s32);
extern s32 data_021430b4;
extern u32 data_021430b8;
extern s32 **data_02138a64;
extern s32 *data_02138a60;

/* Allocates in one block baseSize bytes plus all the areas recorded beforehand, then writes the address of each
 * into its pointer. Returns the block or 0. */
s32 Bink_PushMallocCommit(s32 baseSize) {
    u32 i;
    s32 memory;
    s32 cursor;
    baseSize      = (baseSize + 0x1F) & ~0x1F;
    memory        = radmalloc(data_021430b4 + baseSize);
    i             = 0;
    data_021430b4 = i;
    if (memory != 0) {
        cursor = memory + baseSize;
        for (; i < data_021430b8; i++) {
            *data_02138a64[i] = cursor;
            cursor += data_02138a60[i];
        }
    }
    data_021430b8 = 0;
    return memory;
}
