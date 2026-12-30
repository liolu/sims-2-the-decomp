/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
s32 Hotel_IsRoomBuilt(void *, s32);
void ZoneExit_Enter(void *);
void Sound_PlayAt(s32, void *);

/* When the player touches exit zone: goes to room +0x19 if it is built or under construction; otherwise plays
 * refusal sound 0xCC once (room noted at +0x4820). */
void State_TryEnterExit(GameState *state, Zone *zone) {
    u8 destRoom;
    if (Hotel_IsRoomBuilt(state->hotel, zone->destRoom) != 0 ||
        *(s32 *) ((u8 *) state + 0x4420 + zone->destRoom * 4) > state->now) {
        state->refusedRoom = 0x21;
        ZoneExit_Enter(zone);
        return;
    }
    destRoom = zone->destRoom;
    if (state->refusedRoom == destRoom) {
        return;
    }
    if (destRoom == 0x1c) {
        return;
    }
    if (destRoom == 0x15) {
        return;
    }
    state->refusedRoom = destRoom;
    Sound_PlayAt(0xcc, zone);
}
