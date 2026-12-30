/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

extern void Wireless_DebugPrintf(void *);

/* Writes the name of wireless error code errCode (0 to 15) to the debug trace; no visible effect in the final
 * game. */
void Wireless_PrintErrorCode(u32 errCode) {
    volatile s32 pad;

    switch (errCode) {
        case 0:
            Wireless_DebugPrintf(&data_02135d78);
            break;
        case 1:
            Wireless_DebugPrintf(&data_02135d8c);
            break;
        case 2:
            Wireless_DebugPrintf(&data_02135da0);
            break;
        case 3:
            Wireless_DebugPrintf(&data_02135db8);
            break;
        case 4:
            Wireless_DebugPrintf(&data_02135dd4);
            break;
        case 5:
            Wireless_DebugPrintf(&data_02135dec);
            break;
        case 6:
            Wireless_DebugPrintf(&data_02135e04);
            break;
        case 7:
            Wireless_DebugPrintf(&data_02135e20);
            break;
        case 8:
            Wireless_DebugPrintf(&data_02135e38);
            break;
        case 9:
            Wireless_DebugPrintf(&data_02135e50);
            break;
        case 10:
            Wireless_DebugPrintf(&data_02135e64);
            break;
        case 11:
            Wireless_DebugPrintf(&data_02135e80);
            break;
        case 12:
            Wireless_DebugPrintf(&data_02135e98);
            break;
        case 13:
            Wireless_DebugPrintf(&data_02135eb4);
            break;
        case 14:
            Wireless_DebugPrintf(&data_02135ed4);
            break;
        case 15:
            Wireless_DebugPrintf(&data_02135ee8);
            break;
    }
}
