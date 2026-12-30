#include "m2c.h"

typedef struct Func020826E4Obj {
    u8 unk_00[0x20];
    s32 unk_20;
} Func020826E4Obj;

/* Copies into *endTime the end date of the waiting or stay (+0x20, in seconds) of NPC record record. */
void Npc_GetStayEndTime(s32 *endTime, void *record) {
    Func020826E4Obj *entry = (Func020826E4Obj *) record;

    *endTime = entry->unk_20;
}
