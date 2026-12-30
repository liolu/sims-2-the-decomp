/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"
extern s32 data_0213891c;
extern s32 data_02142f78;
extern s32 *data_02138924;
extern s32 *data_02138920;
extern u32 data_02142f74;
s32 *radmalloc(s32);
void radfree(s32 *);
void __copy_mem(s32 *, s32 *, s32);

/* Records an area to allocate later: target = address of the pointer to fill, size = size rounded to 32; grows the
 * list if it is full. */
void Bink_PushMallocAdd(s32 target, u32 size) {
    s32 *newTargets;
    s32 *newSizes;
    s32 capacity;
    s32 count;
    u32 x;
    u32 rounded;
    u32 pad;

    capacity = data_0213891c;
    count    = data_02142f78;
    if (capacity == count) {
        newTargets = radmalloc(capacity << 4);
        newSizes   = newTargets + data_0213891c * 2;
        __copy_mem(newTargets, data_02138924, data_0213891c << 2);
        __copy_mem(newSizes, data_02138920, data_0213891c << 2);
        data_0213891c = data_0213891c << 1;
        if (data_0213891c != 0x40) {
            radfree(data_02138924);
        }
        data_02138924 = newTargets;
        data_02138920 = newSizes;
    }
    rounded = (size + 0x1f) & ~0x1fU;
    pad     = (((data_02142f74 >> 5) & 0x1f) + 0x21 - ((rounded >> 5) & 0x1f)) & 0x1f;
    rounded = rounded + (pad << 5);
    data_02142f74 += rounded;
    data_02138920[data_02142f78]   = rounded;
    data_02138924[data_02142f78++] = target;
}
