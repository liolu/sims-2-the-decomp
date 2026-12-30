/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk0213d7b0 {
    s32 unk0;
    u32 now;
    u8 unk8[0xA0];
    u32 start;
    u32 unkAC;
    u32 elapsed;
    u32 percent;
} Unk0213d7b0;

extern Unk0213d7b0 gLoadSave;

/* Resets the cursor and the bit position of the save buffer to the start, before a read. */
void Save_RewindBuffer(void) {
    gLoadSave.start   = gLoadSave.now;
    gLoadSave.unkAC   = 0;
    gLoadSave.elapsed = gLoadSave.now - gLoadSave.start;
    gLoadSave.percent = gLoadSave.elapsed * 100 / 2720;
}
