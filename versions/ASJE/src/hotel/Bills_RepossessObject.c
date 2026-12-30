/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u8 slot[0x54];
    s32 count;
} Ent;

typedef struct {
    u8 pad0[0x7bc];
    u8 f7bc[0x1a];
    u8 b7d6;
} Sub;

typedef struct {
    u8 pad0[0x21dc];
    Sub sub;
    u8 pad29b3[0x3030 - 0x29b3];
    u8 f3030[0x41f8 - 0x3030];
    Ent ents[6];
    u8 pad4408[0x480c - 0x4408];
    s32 now;
} G;

extern G *gState;
extern s32 gGuisseppiObjectActions[];
extern s8 data_0211d71c[];

s32 Hotel_GetGuestRoomId(s32 i);
s32 Hotel_IsRoomBuilt(void *p, s32 id);
s32 Hotel_IsPenthouseOccupied(void *p);
u32 Random_GetUpTo(u32 n);
u8 *ObjectDef_GetObject(s32 id);
s32 Npc_GetVoiceSound(void *p, s32 n);
void Hotel_RemoveObject(void *p, s32 a, s32 b);
void Phone_ReceiveCall(void *p, s32 a, s32 b, s32 c, void *d, void *e);

/* Unpaid bills: removes a random piece of furniture from a built guest room, sends message 0x49E (object seized)
 * and records the date at +4. */
void Bills_RepossessObject(BillState *bills) {
    s32 candidates[6];
    s32 a[4];
    u8 b[4];
    s32 candidateCount;
    s32 i;
    s32 roomIndex;
    s32 objectSlot;
    s32 objectId;
    s32 entry;
    s32 tk;
    s32 voice;
    volatile s32 *ent;
    Sub *s;
    s32 *pa;
    u8 *pb;

    candidateCount         = 0;
    bills->lastSeizureTime = gState->now;
    for (i = 0; i < 6; i++) {
        if (Hotel_IsRoomBuilt(gState->ents, Hotel_GetGuestRoomId(i)) != 0 && gState->ents[i].count != 0 &&
            (i != 5 || Hotel_IsPenthouseOccupied(gState->ents) == 0)) {
            candidates[candidateCount++] = i;
        }
    }
    if (candidateCount == 0) {
        return;
    }
    roomIndex  = candidates[Random_GetUpTo((u16) (candidateCount - 1))];
    objectSlot = Random_GetUpTo((u16) (gState->ents[roomIndex].count - 1));
    objectId   = gState->ents[roomIndex].slot[objectSlot * 4];
    entry      = 0;
    ent        = gGuisseppiObjectActions;
    while (*ent != 0x14B) {
        if (objectId == *ent) {
            break;
        }
        ent += 3;
        entry++;
    }
    tk = entry * 12;
    if (*(s32 *) ((u8 *) gGuisseppiObjectActions + tk) == 0x14B) {
        return;
    }
    if (*(s8 *) ((u8 *) data_0211d71c + tk) == -1) {
        return;
    }
    pa    = (s32 *) &a;
    pa[0] = 0;
    pa[1] = 0;
    pa[2] = 0;
    pa[3] = 0;
    a[1]  = *(u16 *) (ObjectDef_GetObject(objectId) + 8);
    pb    = (u8 *) &b;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    s     = &gState->sub;
    voice = Npc_GetVoiceSound(s->f7bc, s->b7d6 + 4);
    Hotel_RemoveObject(gState->ents, roomIndex, objectSlot);
    Phone_ReceiveCall(gState->f3030, 0x2d, 0x49e, voice, a, b);
}
