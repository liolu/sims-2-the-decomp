/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern s32 data_0213d274;
extern s32 gRandomTable;
extern u32 *data_0213d284;

/* Returns a number between minValue and maxValue inclusive, drawn from the fast secondary stream used by
 * particles. */
s32 Random_GetRangeFast(s32 minValue, s32 maxValue) {
    s32 temp_r1_2;
    u32 *temp_lr;
    u32 temp_ip;
    u32 temp_ip_2;
    u32 temp_ip_3;
    u32 temp_r1;
    u32 masked;

    temp_r1_2     = data_0213d274 - 1;
    data_0213d274 = temp_r1_2;
    if (temp_r1_2 < 0) {
        data_0213d274 = 0x26F;
        data_0213d284 = (u32 *) (gRandomTable + 4);
    }
    temp_lr       = data_0213d284;
    data_0213d284 = temp_lr + 1;
    temp_ip       = *temp_lr;
    temp_ip_2     = temp_ip ^ (temp_ip >> 0xB);
    temp_ip_3     = temp_ip_2 ^ (0x9D2C5680 & (temp_ip_2 << 7));
    temp_r1       = temp_ip_3 ^ (0xEFC60000 & (temp_ip_3 << 0xF));
    masked        = (temp_r1 ^ (temp_r1 >> 0x12)) & 0x7FFF;
    return minValue + ((s32) (masked * (u32) ((maxValue - minValue) + 1)) >> 0xF);
}
