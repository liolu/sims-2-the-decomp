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
extern u8 data_02135b54[];
extern u8 data_02135120[];
extern s32 data_02135a44[];
extern u8 data_02135b2c[];
extern u8 data_02135b34[];
extern u16 data_02140030;
extern s32 data_02140060;
extern Q data_021400a0;
extern u16 data_02140034;
extern u8 data_021362d4[];
extern u8 data_021352f4[];
extern s32 data_02135a6c[];
extern u8 data_021362c0[];
extern s32 data_0214006c;
extern u8 data_021362ac[];
extern u8 data_021401a0[];
extern u8 data_02135104[];
extern u8 data_02136298[];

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

    Wireless_DebugPrintf(data_02135b54, data_02135120, gWhSysState);
    Wireless_DebugPrintf(data_02135b2c, data_02135a44[gWhSysState], gWhSysState);
    k2          = K2;
    gWhSysState = k2;
    Wireless_DebugPrintf(data_02135b34, data_02135a44[k2], &gWhSysState);
    data_02140030    = channel;
    data_02140060    = (s32) HostList_AddOrRefresh;
    data_021400a0.f4 = 0;
    data_02140034    = 0;
    data_021400a0.fc = address[2];
    data_021400a0.fa = address[1];
    data_021400a0.f8 = address[0];
    Wireless_DebugPrintf(data_021362d4, data_021352f4, gWhSysState);

    allowedMask = WM_GetAllowedChannel();
    if (allowedMask == 0x8000) {
        Wireless_DebugPrintf(data_021362c0, data_021352f4, data_02135a6c[3]);
        if (gWhSysState != 9) {
            data_0214006c = 3;
        }
        ok = 0;
    } else if (allowedMask == 0) {
        Wireless_DebugPrintf(data_021362ac, data_021352f4, data_02135a6c[0x58 / 4]);
        if (gWhSysState != 9) {
            data_0214006c = 0x16;
        }
        ok = 0;
    } else {
        fixedChannel = data_02140030;
        if (fixedChannel == 0) {
            channelNo = data_021400a0.f4;
            do {
                channelNo = (u16) (channelNo + 1);
                if (channelNo > 0x10) {
                    channelNo = 1;
                }
            } while ((allowedMask & (1 << (channelNo - 1))) == 0);
            data_021400a0.f4 = channelNo;
        } else {
            data_021400a0.f4 = fixedChannel;
        }
        data_021400a0.f6 = WM_GetDispersionScanPeriod();
        data_021400a0.p  = (s32) data_021401a0;
        scanResult       = WM_StartScan(WH_StateOutStartScan, &data_021400a0);
        if (scanResult != 2) {
            if (scanResult >= 0 && (u32) scanResult < 0x17) {
                errName = data_02135a6c[scanResult];
            } else {
                errName = (s32) data_02135104;
            }
            Wireless_DebugPrintf(data_02136298, data_021352f4, errName);
            if (gWhSysState != 9) {
                data_0214006c = scanResult;
            }
            ok = 0;
        } else {
            ok = 1;
        }
    }

    if (ok != 0) {
        return 1;
    }
    Wireless_DebugPrintf(data_02135b2c, data_02135a44[gWhSysState], gWhSysState);
    k9          = K9;
    gWhSysState = k9;
    Wireless_DebugPrintf(data_02135b34, data_02135a44[k9], &gWhSysState);
    return 0;
}
