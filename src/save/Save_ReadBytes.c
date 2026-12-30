/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    u8 pad[0xA8];
    s32 a8;
    s32 ac;
} G;
extern G gLoadSave;
void Mem_Copy(void *, s32, s32);

/* Copies into dest the next size bytes of the save buffer and advances the cursor. */
void Save_ReadBytes(void *dest, s32 size) {
    if (gLoadSave.ac > 0) {
        gLoadSave.a8 = gLoadSave.a8 + 1;
        gLoadSave.ac = 0;
    }
    Mem_Copy(dest, gLoadSave.a8, size);
    gLoadSave.a8 += size;
}
