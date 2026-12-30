#include "m2c.h"

M2C_UNK RoomLight_Apply(s32);

/* Applies room lighting number arg1 before drawing an actor; world is the World, lighting at +0x100. */
void World_ApplyRoomLight(s32 world) {
    RoomLight_Apply(world + 0x100);
}
