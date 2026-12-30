/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct List {
    u8 pad_00[0x30];
    u16 unk_30;
    s8 unk_32;
    u8 pad_33;
} List;

extern s32 gScreen;
extern List gActorLists;
extern List data_027e0048;
extern void *data_02139400[];
extern s32 data_02139280[];
extern u8 data_0213927c[];
extern List gActorListsOther;
extern List data_021392c8;
extern u32 data_021393fc;
void *Mem_AllocZeroed(u32 size, s32 id, s32 align);
void CListManager_SetBlockSize(List *, s8);

/* Creates the actor lists of both screens (30 and 40 nodes) and clears the data_02139400 tile cache. */
void ActorList_InitAll(void) {
    s32 i;
    s32 screen;

    for (i = 0; i < 2; i++) {
        screen                = gScreen;
        data_02139400[screen] = Mem_AllocZeroed(0xE0, 3, 4);
        data_02139280[screen] = 0;
        data_0213927c[screen] = 0;
        if (screen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
    }
    CListManager_SetBlockSize(&gActorListsOther, 0x1E);
    CListManager_SetBlockSize(&gActorLists, 0x1E);
    CListManager_SetBlockSize(&data_021392c8, 0x28);
    CListManager_SetBlockSize(&data_027e0048, 0x28);
    gActorLists.unk_30 = 4;
    data_021393fc      = 0;
}
