/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
void State_SetFlag(s32, s32, s32);
extern u8 *gState;
typedef struct {
    u8 a, b;
} P2;
typedef struct {
    u8 unk_000[0x336];
    P2 e[2];
} SS;
static inline u32 look(SS *base, s32 key) {
    s32 i;
    for (i = 0; i < 1; i++) {
        if (key == base->e[i].a) {
            return base->e[i].b;
        }
    }
    return 0x58;
}
static inline void setbit(u32 *a, s32 n, s32 v) {
    a[n >> 5] = (~(1 << (n & 0x1F)) & a[n >> 5]) | (v << (n & 0x1F));
}

/* Marks room room as built or not (bits +0x218, that is State+0x4418) and sets the associated flag; room 0x1C also
 * records the time. */
void Hotel_SetRoomBuilt(HotelData *hotel, s32 room, s32 built) {
    u32 flagId;
    setbit((u32 *) hotel->roomsBuilt, room, built);
    flagId = look((SS *) hotel, room);
    if (flagId != 0x58) {
        State_SetFlag((s32) gState, flagId, 1);
        if (room == hotel->builtTriggerRoom) {
            hotel->builtTriggerRoom = 0x21;
            hotel->builtTriggerFlag = 0x58;
        }
    }
    if (room != 0x1C) {
        return;
    }
    if (built != 0) {
        u8 *d                 = gState;
        *(s32 *) (d + 0x44dc) = *(s32 *) (d + 0x4814);
    }
}
