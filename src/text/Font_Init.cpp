/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern "C" void Mem_Set(void *, s32, s32);
extern "C" void Font_Load(s32, s32);
extern u8 gTextContexts;
extern u8 data_0213ddc8;
extern u8 gFontFiles;
typedef struct {
    u16 a, b, c, d;
} E8;

/* Clears the text state and loads the nine game fonts (files listed in table gFontFiles). */
extern "C" void Font_Init(void) {
    u32 i;
    s32 zero;
    u8 *entry;
    Mem_Set(&gTextContexts, 0, 0x88);
    Mem_Set(&data_0213ddc8, 0, 0x1f8);
    entry = &data_0213ddc8;
    i     = 0;
    zero  = 0;
    do {
        *(u16 *) entry = ((E8 *) &gFontFiles)[i].a;
        Font_Load(i, zero);
        i++;
        entry = entry + 0x38;
    } while (i < 9);
}
