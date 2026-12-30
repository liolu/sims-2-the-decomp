/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern GameState *gState;
s32 Hotel_GetScore(s32 a);

/* Writes into *outPrice the part of the night price due to the hotel score, multiplied by room type roomType: 0x1D
 * x2.1, 0x0F x2.2, 0x12 x2.3, 8 x2.4, 0x14 x2.5. */
void Room_GetScoreRate(s32 *outPrice, s32 roomType) {
    volatile s32 scratch[0x15];
    enum {
        EA = 0x2333,
        EB = 0x24cc,
        EC = 0x2800,
        ED = 0x2666,
        EE = 0x2199
    } k;
    s32 scaled;

    *outPrice = Hotel_GetScore(((s32) gState) + 0x4200) << 12;
    switch (roomType) {
        case 0x1d:
            k           = EE;
            scratch[0]  = k;
            scratch[5]  = k;
            scaled      = (s32) (((s64) *outPrice * k + 0x800) >> 12);
            scratch[6]  = scaled;
            scratch[15] = scaled;
            *outPrice   = scaled;
            break;
        case 0xf:
            k           = EA;
            scratch[1]  = k;
            scratch[7]  = k;
            scaled      = (s32) (((s64) *outPrice * k + 0x800) >> 12);
            scratch[8]  = scaled;
            scratch[16] = scaled;
            *outPrice   = scaled;
            break;
        case 0x12:
            k           = EB;
            scratch[2]  = k;
            scratch[9]  = k;
            scaled      = (s32) (((s64) *outPrice * k + 0x800) >> 12);
            scratch[10] = scaled;
            scratch[17] = scaled;
            *outPrice   = scaled;
            break;
        case 8:
            k           = ED;
            scratch[3]  = k;
            scratch[11] = k;
            scaled      = (s32) (((s64) *outPrice * k + 0x800) >> 12);
            scratch[12] = scaled;
            scratch[18] = scaled;
            *outPrice   = scaled;
            break;
        case 0x14:
            k           = EC;
            scratch[4]  = k;
            scratch[13] = k;
            scaled      = (s32) (((s64) *outPrice * k + 0x800) >> 12);
            scratch[14] = scaled;
            scratch[19] = scaled;
            *outPrice   = scaled;
            break;
    }
}
