/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 a;
    u8 *p;
} Ent;
typedef struct {
    Ent *ents;
    u16 w4;
    u16 cnt;
} Hdr;
extern s32 __cxa_vec_newinit(s32, s32, s32, s32, void *, s32);
extern void ScriptGroup_EntryCtor(void);

/* Prepares spawn group group, number number, from the room data room: one record per actor to create. */
void ScriptGroup_Load(Hdr *group, u8 *heap, s16 number, u8 *room) {
    u16 padding;
    u8 actorCount;
    u8 *entryData;
    u32 i;

    group->cnt = room[3];
    group->w4  = number;
    if (group->cnt == 0) {
        return;
    }
    actorCount = room[3];
    padding    = actorCount & 3;
    if (padding == 1) {
        padding = 3;
    } else if (padding == 2) {
        padding = 2;
    } else if (padding == 3) {
        padding = 1;
    }
    entryData   = room + 4 + (u16) (actorCount + padding);
    group->ents = (Ent *) __cxa_vec_newinit(*(s32 *) (heap + 0xC), group->cnt, 8, 0, (void *) ScriptGroup_EntryCtor, 0);
    i           = 0;
    *(s32 *) (heap + 0xC) = *(s32 *) (heap + 0xC) + (group->cnt * 8 + 8);
    if (group->cnt <= i) {
        return;
    }
    do {
        group->ents[i].p = entryData;
        entryData += room[4 + i];
        i++;
    } while (i < group->cnt);
}
