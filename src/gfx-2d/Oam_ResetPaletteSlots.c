/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Entry02049c74 {
    u8 unk0[4];
    u16 id;
    u8 unk6[6];
} Entry02049c74;

typedef struct Table02049c74 {
    Entry02049c74 entries[16];
    s32 unkC0;
} Table02049c74;

extern Table02049c74 gOamPaletteSlots[];
extern s32 gScreen;
void Mem_Set(void *, s32, u32);

/* Frees the 16 sprite palette slots of the current screen (gOamPaletteSlots). */
void Oam_ResetPaletteSlots(void) {
    u32 i;
    Mem_Set(&gOamPaletteSlots[gScreen], 0, sizeof(Table02049c74));
    for (i = 0; i < 16; i++) {
        gOamPaletteSlots[gScreen].entries[i].id = 0xFF;
    }
}
