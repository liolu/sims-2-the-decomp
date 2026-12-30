/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct Entry0211f9ec {
    u8 unk0;
    u8 unk1;
    u8 value;
    u8 unk3;
} Entry0211f9ec;

extern Entry0211f9ec gRoomBuildInfo[];

/* Computes the hotel score: sum of byte +2 of gRoomBuildInfo for each of the 33 rooms built (100 at most is
 * displayed). */
s32 Hotel_GetScore(HotelData *hotel) {
    s32 i;
    s32 sum = 0;
    for (i = 0; i < 33; i++) {
        if ((1 << (i & 31)) & ((u32 *) hotel->roomsBuilt)[i >> 5]) {
            sum += gRoomBuildInfo[i].value;
        }
    }
    return sum;
}
