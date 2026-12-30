/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void Wireless_DebugPrintf(void *);
extern u8 data_02135864;
extern u8 data_02135878;
extern u8 data_0213588c;
extern u8 data_021358a4;
extern u8 data_021358c0;
extern u8 data_021358d8;
extern u8 data_021358f0;
extern u8 data_0213590c;
extern u8 data_02135924;
extern u8 data_0213593c;
extern u8 data_02135950;
extern u8 data_0213596c;
extern u8 data_02135984;
extern u8 data_021359a0;
extern u8 data_021359c0;
extern u8 data_021359d4;

/* Writes the name of wireless error code errCode (0 to 15) to the debug trace; no visible effect in the final
 * game. */
void Wireless_PrintErrorCode(u32 errCode) {
    volatile s32 pad;

    switch (errCode) {
        case 0:
            Wireless_DebugPrintf(&data_02135864);
            break;
        case 1:
            Wireless_DebugPrintf(&data_02135878);
            break;
        case 2:
            Wireless_DebugPrintf(&data_0213588c);
            break;
        case 3:
            Wireless_DebugPrintf(&data_021358a4);
            break;
        case 4:
            Wireless_DebugPrintf(&data_021358c0);
            break;
        case 5:
            Wireless_DebugPrintf(&data_021358d8);
            break;
        case 6:
            Wireless_DebugPrintf(&data_021358f0);
            break;
        case 7:
            Wireless_DebugPrintf(&data_0213590c);
            break;
        case 8:
            Wireless_DebugPrintf(&data_02135924);
            break;
        case 9:
            Wireless_DebugPrintf(&data_0213593c);
            break;
        case 10:
            Wireless_DebugPrintf(&data_02135950);
            break;
        case 11:
            Wireless_DebugPrintf(&data_0213596c);
            break;
        case 12:
            Wireless_DebugPrintf(&data_02135984);
            break;
        case 13:
            Wireless_DebugPrintf(&data_021359a0);
            break;
        case 14:
            Wireless_DebugPrintf(&data_021359c0);
            break;
        case 15:
            Wireless_DebugPrintf(&data_021359d4);
            break;
    }
}
