/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gLoadSave[];

void Mem_Set(u8 *a, s32 b, s32 c);

/* Clears the save buffer, resets its cursor to the start and updates the checksum before a write. */
void Save_ClearBuffer(void) {
    u8 *buffer;
    u16 *wordPtr;
    s32 wordsLeft;
    u16 checksum;
    u32 usedBytes;

    Mem_Set(*(u8 **) (gLoadSave + 4), 0, 0xAA0);
    buffer                           = *(u8 **) (gLoadSave + 4);
    usedBytes                        = *(u32 *) (gLoadSave + 4) - (u32) buffer;
    checksum                         = 0;
    *(u32 *) (gLoadSave + 0xA8)      = (u32) buffer;
    *(u32 *) (gLoadSave + 0xAC)      = 0;
    *(u32 *) (gLoadSave + 0xB0)      = usedBytes;
    *(u32 *) (gLoadSave + 0xB4)      = (usedBytes * 100) / 0xAA0;
    *(u16 *) (buffer + 0xA00 + 0x9E) = 0;
    wordPtr                          = (u16 *) buffer;
    wordsLeft                        = 0x550;
    do {
        checksum = checksum + *wordPtr++;
        wordsLeft--;
    } while (wordsLeft > 0);
    *(u16 *) (buffer + 0xA00 + 0x9E) = (u16) (-checksum);
}
