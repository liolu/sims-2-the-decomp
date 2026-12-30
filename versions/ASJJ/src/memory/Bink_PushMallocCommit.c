/* compiler: 1.2/sp3 */
#include "m2c.h"
s32 radmalloc(s32);
extern s32 data_02142bd4;
extern u32 data_02142bd8;
extern s32 **data_02138550;
extern s32 *data_0213854c;

/* Allocates in one block baseSize bytes plus all the areas recorded beforehand, then writes the address of each
 * into its pointer. Returns the block or 0. */
s32 Bink_PushMallocCommit(s32 baseSize) {
    u32 i;
    s32 memory;
    s32 cursor;
    baseSize      = (baseSize + 0x1F) & ~0x1F;
    memory        = radmalloc(data_02142bd4 + baseSize);
    i             = 0;
    data_02142bd4 = i;
    if (memory != 0) {
        cursor = memory + baseSize;
        for (; i < data_02142bd8; i++) {
            *data_02138550[i] = cursor;
            cursor += data_0213854c[i];
        }
    }
    data_02142bd8 = 0;
    return memory;
}
