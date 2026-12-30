/* compiler: 1.2/sp2p3 */
#include "m2c.h"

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

typedef struct {
    u16 unk_00;
    u16 err;
    u16 unk_04;
    u16 unk_06;
    u16 type;
    u8 mac[6];
    u8 unk_10[0x26];
    u16 unk_36;
    u8 unk_38[4];
    s32 unk_3c;
    u8 unk_40[3];
    u8 flags;
} Ev;

typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} D200;

void Wireless_DebugPrintf();
s32 WM_GetAllowedChannel(void);
u16 WM_GetDispersionScanPeriod(void);
s32 WM_StartScan();
s32 WM_EndScan();
void OS_SpinWait(u32 t);
void DC_InvalidateRange(void *p, s32 n);
void WH_StateOutEndScan(void);
void WH_StateOutStartScan(Ev *arg0);

extern s32 gWhSysState;
extern s32 data_02135b84[];
extern u8 data_02135c6c[];
extern u8 data_02135c74[];
extern u16 data_02140170;
extern void (*data_021401a0)(void *);
extern Q data_021401e0;
extern u16 data_02140174;
extern u8 data_02136414[];
extern u8 data_02135434[];
extern s32 data_02135bac[];
extern u8 data_02136400[];
extern s32 data_021401ac;
extern u8 data_021363ec[];
extern u8 data_021402e0[];
extern u8 data_02135244[];
extern u8 data_021363d8[];
extern u8 data_021364b0[];
extern u8 data_02135500[];
extern u8 data_0213649c[];
extern u8 data_02136464[];
extern D200 data_02140200;
extern u8 data_0213644c[];
extern u8 data_02136438[];
extern u8 data_02136428[];
extern u8 data_021364d8[];
extern u8 data_02135344[];
extern s32 gWhStep;
extern u8 data_021364c4[];
extern s32 gWhTimeout;

static inline void SetState9(void) {
    E9 k9;

    Wireless_DebugPrintf(data_02135c6c, data_02135b84[gWhSysState], gWhSysState);
    k9          = K9;
    gWhSysState = k9;
    Wireless_DebugPrintf(data_02135c74, data_02135b84[k9], &gWhSysState);
}

static inline s32 ErrName(s32 c) {
    return (c >= 0 && (u32) c < 0x17) ? data_02135bac[c] : (s32) data_02135244;
}

static inline s32 Join(void) {
    s32 ret;
    s32 n;

    Wireless_DebugPrintf(data_021364d8, data_02135344, gWhSysState);
    gWhStep       = 0x16;
    data_021401ac = 0;
    ret           = WM_EndScan(WH_StateOutEndScan);
    if (ret == 0) {
        return 1;
    }
    if (ret != 2) {
        Wireless_DebugPrintf(data_021364c4, data_02135344,
                             (ret >= 0 && (u32) ret < 0x17) ? data_02135bac[ret] : (s32) data_02135244);
        if (gWhSysState != 9) {
            data_021401ac = ret;
        }
        return 0;
    }
    n = gWhTimeout;
    while (gWhStep != 0x17 && data_021401ac == 0 && n > 0) {
        OS_SpinWait(0x101D0);
        *(volatile s32 *) &gWhStep;
        n--;
    }
    return data_021401ac == 0;
}

static inline s32 Scan(void) {
    s32 r4;
    u32 r3;
    s32 r2;
    s32 ret;
    s32 res;
    u16 r1h;

    Wireless_DebugPrintf(data_02136414, data_02135434, gWhSysState);

    res = WM_GetAllowedChannel();
    if (res == 0x8000) {
        Wireless_DebugPrintf(data_02136400, data_02135434, data_02135bac[3]);
        if (gWhSysState != 9) {
            data_021401ac = 3;
        }
        ret = 0;
    } else if (res == 0) {
        Wireless_DebugPrintf(data_021363ec, data_02135434, data_02135bac[0x58 / 4]);
        if (gWhSysState != 9) {
            data_021401ac = 0x16;
        }
        ret = 0;
    } else {
        r1h = data_02140170;
        if (r1h == 0) {
            r3 = data_021401e0.f4;
            do {
                r3 = (u16) (r3 + 1);
                if (r3 > 0x10) {
                    r3 = 1;
                }
            } while ((res & (1 << (r3 - 1))) == 0);
            data_021401e0.f4 = r3;
        } else {
            data_021401e0.f4 = r1h;
        }
        data_021401e0.f6 = WM_GetDispersionScanPeriod();
        data_021401e0.p  = (s32) data_021402e0;
        r4               = WM_StartScan(WH_StateOutStartScan, &data_021401e0);
        if (r4 != 2) {
            if (r4 >= 0 && (u32) r4 < 0x17) {
                r2 = data_02135bac[r4];
            } else {
                r2 = (s32) data_02135244;
            }
            Wireless_DebugPrintf(data_021363d8, data_02135434, r2);
            if (gWhSysState != 9) {
                data_021401ac = r4;
            }
            ret = 0;
        } else {
            ret = 1;
        }
    }
    return ret;
}

/* Scan callback: keeps only hosts with the game id (0x800025) and an open entry, then restarts the scan on the
 * next channel. */
void WH_StateOutStartScan(Ev *scanInfo) {
    Wireless_DebugPrintf(data_021364b0, data_02135500, gWhSysState);
    if (scanInfo->err != 0) {
        Wireless_DebugPrintf(data_0213649c, data_02135500, ErrName(scanInfo->err));
        {
            s32 code = scanInfo->err;
            s32 s    = gWhSysState;
            E9 k9;
            if (s != 9) {
                data_021401ac = code;
            }
            Wireless_DebugPrintf(data_02135c6c, data_02135b84[s], s);
            k9          = K9;
            gWhSysState = k9;
            Wireless_DebugPrintf(data_02135c74, data_02135b84[k9], &gWhSysState);
        }
        return;
    }
    if (gWhSysState != 2) {
        return;
    }
    switch (scanInfo->type) {
        case 3:
            return;
        case 4:
            break;
        case 5:
            Wireless_DebugPrintf(data_02136464, scanInfo->mac[0], scanInfo->mac[1], scanInfo->mac[2], scanInfo->mac[3],
                                 scanInfo->mac[4], scanInfo->mac[5]);
            if (scanInfo->unk_36 < 8 || scanInfo->unk_3c != data_02140200.unk_08) {
                Wireless_DebugPrintf(data_0213644c);
                break;
            }
            if ((scanInfo->flags & 1) == 0) {
                Wireless_DebugPrintf(data_02136438);
                break;
            }
            Wireless_DebugPrintf(data_02136428);
            DC_InvalidateRange(data_021402e0, 0xc0);
            if (data_021401a0 != 0) {
                data_021401a0(data_021402e0);
            }
            if (data_02140174 != 0) {
                if (Join() != 0) {
                    return;
                }
                SetState9();
                return;
            }
            break;
    }
    if (Scan() != 0) {
        return;
    }
    SetState9();
}
