/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
typedef struct {
    s32 v;
} W;
typedef struct {
    u16 v[68];
} T68;
extern "C" {
extern s32 gState;
extern u8 data_ov002_0214bfa8;
extern u8 data_ov002_0214bfaa;
extern u8 data_ov002_0214bfac;
extern u8 data_ov002_0214bfae;
extern u8 data_ov002_0214bfb0;
extern u8 data_ov002_0214bfb2;
extern u8 data_ov002_0214bfb4;
extern u8 data_ov002_0214bfb6;
extern u8 data_ov002_0214bfb8;
extern u8 data_ov002_0214bfba;
extern u8 data_ov002_0214bfbc;
extern u8 data_ov002_0214c068;

s32 Random_GetRange(s32, s32);
void Random_SetSeed(s32);
void RTC_GetDateTime(s32 *, s32 *);
s32 Npc_HasQuest(s32, s32, s32);
u8 *Npc_FindQuest(s32, s32, s32);
s32 State_GetFlag(s32, s32);
s32 ObjectDef_GetEntry(s32);
void CActorSprite_Create(u8 *, s32, s32, W, s32, s32);

/* Picks the 12 general store items with the real date as seed; adds the object asked by quest 0x86D and the two
 * special items of State+0x47A0. */
void CBuyMenu_FillGeneralStore(u8 *self) {
    s32 a38[4];
    s32 time[3];
    T68 stockTable;
    s32 x8[2];
    s32 x10[2];
    s32 x18[2];
    s32 x20[2];
    s32 x28[2];
    s32 x30[2];
    s32 newSeed;
    s32 itemId;
    u8 i;
    u32 z;
    u32 lastIndex;
    u8 k;
    u32 tableCount;
    s32 j;
    s32 *gp;
    s32 tableOffset;
    u8 *slot;

    ((CBuyMenu *) self)->shopKind = 0;
    newSeed                       = Random_GetRange(0, 100000);
    newSeed += Random_GetRange(0, 100000);
    newSeed += Random_GetRange(0, 100000);
    newSeed += Random_GetRange(0, 100000);
    RTC_GetDateTime(a38, time);
    Random_SetSeed(a38[1] + (a38[2] + a38[0]));
    itemId = Random_GetRange(0, 9);
    if (itemId % 2 != 0) {
        itemId -= 1;
    }
    ((CBuyMenu *) self)->itemId0 = itemId + 0xa5;
    ((CBuyMenu *) self)->itemId1 = Random_GetRange(0, 7) + 0xbb;
    itemId                       = Random_GetRange(0, 11);
    if (itemId % 2 != 0) {
        itemId -= 1;
    }
    ((CBuyMenu *) self)->itemId2 = itemId + 0xf4;
    itemId                       = Random_GetRange(0, 11);
    if (itemId % 2 != 0) {
        itemId -= 1;
    }
    ((CBuyMenu *) self)->itemId3 = itemId + 0x10c;
    ((CBuyMenu *) self)->itemId4 = Random_GetRange(0, 5) + 0x124;
    ((CBuyMenu *) self)->itemId5 = Random_GetRange(0, 5) + 0x8e;
    stockTable                   = *(T68 *) &data_ov002_0214c068;
    tableCount                   = 0;
    if (stockTable.v[0] != 0x1a1) {
        do {
            tableCount = (u16) (tableCount + 1);
        } while (stockTable.v[tableCount] != 0x1a1);
    }
    lastIndex = (u16) (tableCount - 1);
    i         = 6;
    z         = 0;
    do {
        itemId                 = stockTable.v[Random_GetRange(z, lastIndex)];
        slot                   = self + i * 4;
        *(s32 *) (slot + 0x3c) = itemId;
        k                      = z;
        if (i > z) {
            do {
                if (*(s32 *) (slot + 0x3c) == *(s32 *) (self + k * 4 + 0x3c)) {
                    i = (u8) (i - 1);
                    break;
                }
                k = (u8) (k + 1);
            } while (k < i);
        }
        i = (u8) (i + 1);
    } while (i < 12);
    if (Npc_HasQuest(gState + 0x21dc, 0x86d, -1) != 0) {
        *(s32 *) (self + 0x54) = *(u16 *) (Npc_FindQuest(gState + 0x21dc, 0x86d, -1) + 0x3c) + 0x3b;
    }

    j = 0;
    do {
        if (((u16 *) gState)[j + 0x23d0] != 0) {
            if (State_GetFlag(gState, 0x20) != 0 || ((u16 *) gState)[j + 0x23d0] != 0x8d) {
                ((s32 *) (self + 0x20c))[j]                = ((s32 *) &((CBuyMenu *) self)->itemId0)[j];
                ((s32 *) &((CBuyMenu *) self)->itemId0)[j] = ((u16 *) gState)[j + 0x23d0];
            }
        }
        j += 1;
    } while (j < 2);

    tableOffset = ((CBuyMenu *) self)->shopKind * 0x18;
    x8[1]       = *(s16 *) (&data_ov002_0214bfaa + tableOffset) << 12;
    x8[0]       = *(s16 *) (&data_ov002_0214bfa8 + tableOffset) << 12;
    CActorSprite_Create(self + 0x24, 1, ObjectDef_GetEntry(((CBuyMenu *) self)->itemId0), *(W *) x8, x8[1], 0);
    tableOffset = ((CBuyMenu *) self)->shopKind * 0x18;
    x10[1]      = *(s16 *) (&data_ov002_0214bfae + tableOffset) << 12;
    x10[0]      = *(s16 *) (&data_ov002_0214bfac + tableOffset) << 12;
    CActorSprite_Create(self + 0x28, 2, ObjectDef_GetEntry(((CBuyMenu *) self)->itemId1), *(W *) x10, x10[1], 0);
    tableOffset = ((CBuyMenu *) self)->shopKind * 0x18;
    x18[1]      = *(s16 *) (&data_ov002_0214bfb2 + tableOffset) << 12;
    x18[0]      = *(s16 *) (&data_ov002_0214bfb0 + tableOffset) << 12;
    CActorSprite_Create(self + 0x2c, 3, ObjectDef_GetEntry(((CBuyMenu *) self)->itemId2), *(W *) x18, x18[1], 0);
    tableOffset = ((CBuyMenu *) self)->shopKind * 0x18;
    x20[1]      = *(s16 *) (&data_ov002_0214bfb6 + tableOffset) << 12;
    x20[0]      = *(s16 *) (&data_ov002_0214bfb4 + tableOffset) << 12;
    CActorSprite_Create(self + 0x30, 4, ObjectDef_GetEntry(((CBuyMenu *) self)->itemId3), *(W *) x20, x20[1], 0);
    tableOffset = ((CBuyMenu *) self)->shopKind * 0x18;
    x28[1]      = *(s16 *) (&data_ov002_0214bfba + tableOffset) << 12;
    x28[0]      = *(s16 *) (&data_ov002_0214bfb8 + tableOffset) << 12;
    CActorSprite_Create(self + 0x34, 5, ObjectDef_GetEntry(((CBuyMenu *) self)->itemId4), *(W *) x28, x28[1], 0);
    tableOffset = ((CBuyMenu *) self)->shopKind * 0x18;
    x30[1]      = *(s16 *) (&data_ov002_0214bfbc + 2 + tableOffset) << 12;
    x30[0]      = *(s16 *) (&data_ov002_0214bfbc + tableOffset) << 12;
    CActorSprite_Create(self + 0x38, 6, ObjectDef_GetEntry(((CBuyMenu *) self)->itemId5), *(W *) x30, x30[1], 0);
    ((CBuyMenu *) self)->itemCount = 12;
    Random_SetSeed(newSeed);
}
}
