/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *volatile gState;

s32 Hotel_FindGuestRoom(s32 a);
u16 RoomGrid_GetFileId(s32 a);
s32 RomBin_Load(s32 a);
s32 Mem_New(s32 a, s32 b, s32 c);
s32 CActorObject_CtorFromId(s32 a, s32 b);
void RoomGrid_PlaceActor(s32 a, s32 b, s32 c, s32 d, s32 e);
void RomBin_Unload(s32 a);
void World_SpawnMissionRods(void *a);

/* Creates the furniture placed in the current guest room (State+0x41F8, 0x58 bytes per room) and puts it on its
 * grid. */
void World_SpawnRoomObjects(GameWorld *world) {
    u8 *state;
    u8 *room;
    s32 roomIndex;
    s32 fileId;
    s32 grid;
    s32 i;
    s32 tmp;

    state                             = gState;
    roomIndex                         = Hotel_FindGuestRoom(world->roomId);
    *(s32 *) (state + 0x4000 + 0x4D8) = roomIndex;
    roomIndex                         = *(s32 *) (state + 0x4000 + 0x4D8);
    if (roomIndex != -1) {
        room   = state + 0x41F8 + roomIndex * 0x58;
        fileId = RoomGrid_GetFileId(roomIndex);
        grid   = RomBin_Load(fileId);
        {
            for (i = 0; i < ((RoomFurniture *) room)->objectCount; i++) {
                tmp = Mem_New(0x214, 0, 4);
                if (tmp != 0) {
                    tmp = CActorObject_CtorFromId(tmp, room[i * 4]);
                }
                ((s32 *) (state + 0x4000 + 0x4DC))[i] = tmp;
                RoomGrid_PlaceActor(tmp, room[i * 4 + 1], room[i * 4 + 2], room[i * 4 + 3], grid);
            }
        }
        RomBin_Unload(fileId);
    }
    state = gState;
    if (*(u8 *) (state + 0x2000 + 0xF78) != 0) {
        return;
    }
    tmp = world->roomId;
    if (tmp != 3 && tmp != 0xD) {
        return;
    }
    World_SpawnMissionRods(world);
}
