/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u32 x0;
    u8 pad[0x2C];
} Entry;

typedef struct {
    Entry *sel;
    u32 x4;
} Head;

typedef struct {
    u8 flags[4];
    s32 idx;
    u32 count;
} Tail;

extern void *gCardPages;
extern Head gLoadSave;
extern Entry gSaveSlots[3];

void *Card_GetPageSize(void *, s32, s32);
u32 Mem_AllocZeroed(void *, s32, s32);
u8 Card_HasPage(void *, s32, s32, s32);
void Card_ReadPagePart(void *, s32, s32, s32, Entry *, s32, s32, s32);

/* Allocates the save buffer, reads the headers of the three slots (0x30 bytes) and keeps the most recent one. */
void Save_Init(void) {
    u32 newestId;
    s32 newestSlot;
    s32 i;

    gLoadSave.x4 = Mem_AllocZeroed(Card_GetPageSize(gCardPages, 0, 0), 3, 4);
    newestId     = 0;
    newestSlot   = -1;
    for (i = 0; i < 3; i++) {
        ((u8 *) &gLoadSave)[0x98 + i] = Card_HasPage(gCardPages, 0, i, 0);
        if (((u8 *) &gLoadSave)[0x98 + i]) {
            Card_ReadPagePart(gCardPages, 0, i, 0, &gSaveSlots[i], 0x30, 0, 0);
            if (gSaveSlots[i].x0 > newestId) {
                newestId   = gSaveSlots[i].x0;
                newestSlot = i;
            }
        }
    }
    ((Tail *) ((u8 *) &gLoadSave + 0x98))->count = newestId + 1;
    ((Tail *) ((u8 *) &gLoadSave + 0x98))->idx   = newestSlot;
    gLoadSave.sel                                = newestSlot >= 0 ? &gSaveSlots[newestSlot] : 0;
}
