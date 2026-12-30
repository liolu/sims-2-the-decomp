/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef enum {
    K2 = 2
} E2;
typedef enum {
    K9 = 9
} E9;

typedef struct {
    s32 p;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
} Q;

void Wireless_DebugPrintf();
s32 WM_GetAllowedChannel(void);
u16 WM_GetDispersionScanPeriod(void);
s32 WM_StartScan();
void HostList_AddOrRefresh(void);
void WH_StateOutStartScan(void);
extern s32 gWhSysState;
extern u8 data_02135780[];
extern u8 data_02134d4c[];
extern s32 data_02135670[];
extern u8 data_02135758[];
extern u8 data_02135760[];
extern u16 data_0213fc98;
extern s32 data_0213fcc8;
extern Q data_0213fd00;
extern u16 data_0213fc9c;
extern u8 data_02135f00[];
extern u8 data_02134f20[];
extern s32 data_02135698[];
extern u8 data_02135eec[];
extern s32 data_0213fcd4;
extern u8 data_02135ed8[];
extern u8 data_0213fe00[];
extern u8 data_02134d30[];
extern u8 data_02135ec4[];

/* Starts the wireless host scan: address = address looked for, channel = channel (0 = all); found hosts go into
 * the lobby list. */
s32 WH_StartScan(u16 *address, u16 channel) {
    s32 scanResult;
    u32 channelNo;
    E2 k2;
    E9 k9;
    s32 errName;
    s32 ok;
    s32 allowedMask;
    u16 fixedChannel;

    Wireless_DebugPrintf(data_02135780, data_02134d4c, gWhSysState);
    Wireless_DebugPrintf(data_02135758, data_02135670[gWhSysState], gWhSysState);
    k2          = K2;
    gWhSysState = k2;
    Wireless_DebugPrintf(data_02135760, data_02135670[k2], &gWhSysState);
    data_0213fc98    = channel;
    data_0213fcc8    = (s32) HostList_AddOrRefresh;
    data_0213fd00.f4 = 0;
    data_0213fc9c    = 0;
    data_0213fd00.fc = address[2];
    data_0213fd00.fa = address[1];
    data_0213fd00.f8 = address[0];
    Wireless_DebugPrintf(data_02135f00, data_02134f20, gWhSysState);

    allowedMask = WM_GetAllowedChannel();
    if (allowedMask == 0x8000) {
        Wireless_DebugPrintf(data_02135eec, data_02134f20, data_02135698[3]);
        if (gWhSysState != 9) {
            data_0213fcd4 = 3;
        }
        ok = 0;
    } else if (allowedMask == 0) {
        Wireless_DebugPrintf(data_02135ed8, data_02134f20, data_02135698[0x58 / 4]);
        if (gWhSysState != 9) {
            data_0213fcd4 = 0x16;
        }
        ok = 0;
    } else {
        fixedChannel = data_0213fc98;
        if (fixedChannel == 0) {
            channelNo = data_0213fd00.f4;
            do {
                channelNo = (u16) (channelNo + 1);
                if (channelNo > 0x10) {
                    channelNo = 1;
                }
            } while ((allowedMask & (1 << (channelNo - 1))) == 0);
            data_0213fd00.f4 = channelNo;
        } else {
            data_0213fd00.f4 = fixedChannel;
        }
        data_0213fd00.f6 = WM_GetDispersionScanPeriod();
        data_0213fd00.p  = (s32) data_0213fe00;
        scanResult       = WM_StartScan(WH_StateOutStartScan, &data_0213fd00);
        if (scanResult != 2) {
            if (scanResult >= 0 && (u32) scanResult < 0x17) {
                errName = data_02135698[scanResult];
            } else {
                errName = (s32) data_02134d30;
            }
            Wireless_DebugPrintf(data_02135ec4, data_02134f20, errName);
            if (gWhSysState != 9) {
                data_0213fcd4 = scanResult;
            }
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok != 0) {
        return 1;
    }
    Wireless_DebugPrintf(data_02135758, data_02135670[gWhSysState], gWhSysState);
    k9          = K9;
    gWhSysState = k9;
    Wireless_DebugPrintf(data_02135760, data_02135670[k9], &gWhSysState);
    return 0;
}
