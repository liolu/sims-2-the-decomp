/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void Wireless_DebugPrintf(void *);
extern u8 data_02135c38;
extern u8 data_02135c4c;
extern u8 data_02135c60;
extern u8 data_02135c78;
extern u8 data_02135c94;
extern u8 data_02135cac;
extern u8 data_02135cc4;
extern u8 data_02135ce0;
extern u8 data_02135cf8;
extern u8 data_02135d10;
extern u8 data_02135d24;
extern u8 data_02135d40;
extern u8 data_02135d58;
extern u8 data_02135d74;
extern u8 data_02135d94;
extern u8 data_02135da8;

/* Writes the name of wireless error code errCode (0 to 15) to the debug trace; no visible effect in the final
 * game. */
void Wireless_PrintErrorCode(u32 errCode) {
    volatile s32 pad;

    switch (errCode) {
        case 0:
            Wireless_DebugPrintf(&data_02135c38);
            break;
        case 1:
            Wireless_DebugPrintf(&data_02135c4c);
            break;
        case 2:
            Wireless_DebugPrintf(&data_02135c60);
            break;
        case 3:
            Wireless_DebugPrintf(&data_02135c78);
            break;
        case 4:
            Wireless_DebugPrintf(&data_02135c94);
            break;
        case 5:
            Wireless_DebugPrintf(&data_02135cac);
            break;
        case 6:
            Wireless_DebugPrintf(&data_02135cc4);
            break;
        case 7:
            Wireless_DebugPrintf(&data_02135ce0);
            break;
        case 8:
            Wireless_DebugPrintf(&data_02135cf8);
            break;
        case 9:
            Wireless_DebugPrintf(&data_02135d10);
            break;
        case 10:
            Wireless_DebugPrintf(&data_02135d24);
            break;
        case 11:
            Wireless_DebugPrintf(&data_02135d40);
            break;
        case 12:
            Wireless_DebugPrintf(&data_02135d58);
            break;
        case 13:
            Wireless_DebugPrintf(&data_02135d74);
            break;
        case 14:
            Wireless_DebugPrintf(&data_02135d94);
            break;
        case 15:
            Wireless_DebugPrintf(&data_02135da8);
            break;
    }
}
