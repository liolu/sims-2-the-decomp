/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Unk0213d7b0 {
    u8 unk0[0xA8];
    u8 *cursor;
    s32 bitPos;
} Unk0213d7b0;

extern Unk0213d7b0 gLoadSave;
void *Mem_Copy(void *, void *, u32);

/* Appends size bytes from src to the save buffer at the current cursor (gLoadSave+0xA8). */
void Save_WriteBytes(void *src, u32 size) {
    if (gLoadSave.bitPos > 0) {
        *gLoadSave.cursor &= 0xFF >> (8 - gLoadSave.bitPos);
        gLoadSave.cursor++;
        gLoadSave.bitPos = 0;
    }
    Mem_Copy(gLoadSave.cursor, src, size);
    gLoadSave.cursor += size;
}
