/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

struct Data {
    u32 x0;
    char name[12];
    u8 rest[0xb0];
};

struct Entry {
    Data d;
    s32 timer;
};

class Alloc {};

struct EntryVec {
    Entry *data;
    u32 count, cap;

    Alloc get_alloc() const {
        return Alloc();
    }

    Entry *begin() {
        return data;
    }

    Entry *end() {
        return data + count;
    }

    void erase(u32 first, u32 last) {
        Alloc a = get_alloc();
        (void) a;
        count -= last - first;
    }

    void clear() {
        erase(0, count);
    }
};

extern "C" {
void Wireless_DebugPrintf(const char *fmt, ...);
s32 WM_EndScan(void (*cb)(void *));
s32 WM_EndKeySharing(void (*cb)(void *));
s32 WM_EndMP(void (*cb)(void *));
void OS_SpinWait(s32);
void WH_StateOutEndScan(void *);
void WH_StateOutEndParentKeyShare(void *);
void WH_StateOutEndChildMP(void *);
void WH_StateOutEndParentMP(void *);
s32 WH_Reset(void);
s32 WH_GetSystemState(void);
void WH_ChangeSysState(s32);
s32 WH_StateInEndChild(void);
char *WH_GetWMErrCodeName(s32);
void WH_SetError(s32);
s32 Wireless_WaitForStep(u32);
s32 WH_StateInEndParent(void);

extern EntryVec gHostList;
extern s32 gWhSysState;
extern volatile s32 gWhStep;
extern s32 data_0213fcd4;
extern s32 gWhTimeout;
extern u32 data_0213fcd0;
extern char data_021357d4[];
extern char data_02135fc4[];
extern char data_02134e30[];
extern char data_02135fb0[];
extern char data_021357f0[];
extern char data_021362d8[];
extern char data_02135504[];
extern char data_021362c4[];
extern char data_02135800[];
extern char data_02136350[];
extern char data_02134f8c[];
extern char data_02136338[];
extern char data_02136324[];
extern char data_02136308[];
extern char data_021362ec[];
extern char data_02135d78[];
extern char data_02135574[];
extern char data_02135d64[];
extern char data_02135e38[];
extern char data_021350c4[];
extern char data_02135e20[];
extern char data_02135e0c[];
extern char data_02135df0[];
extern char data_02135dd4[];
extern char data_02135818[];
extern char *data_02135670[];
extern char data_02135758[];
extern char data_02135760[];
extern char *data_02135698[23];
extern char data_02134d30[];

static inline void ChangeState(s32 s) {
    Wireless_DebugPrintf(data_02135758, data_02135670[gWhSysState]);
    gWhSysState = s;
    Wireless_DebugPrintf(data_02135760, data_02135670[gWhSysState]);
}

static inline s32 EndScan(void) {
    s32 r;
    s32 n;

    if (gWhSysState != 2) {
        return 1;
    }
    ChangeState(3);
    Wireless_DebugPrintf(data_02135fc4, data_02134e30, gWhSysState);
    gWhStep       = 0x16;
    data_0213fcd4 = 0;
    r             = WM_EndScan(WH_StateOutEndScan);
    if (r == 0) {
        return 1;
    }
    if (r != 2) {
        Wireless_DebugPrintf(data_02135fb0, data_02134e30,
                             (r >= 0 && r < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[r]
                                                                                              : data_02134d30);
        if (gWhSysState != 9) {
            data_0213fcd4 = r;
        }
        return 0;
    }
    n = gWhTimeout;
    while (gWhStep != 0x17 && data_0213fcd4 == 0 && n > 0) {
        OS_SpinWait(0x101d0);
        gWhStep;
        n--;
    }
    return data_0213fcd4 == 0;
}

static inline s32 EndDataSharing(void) {
    s32 r;

    Wireless_DebugPrintf(data_021362d8, data_02135504);
    gWhStep = 0x26;
    if (gWhSysState != 6) {
        return 0;
    }
    ChangeState(3);
    r = WM_EndKeySharing(WH_StateOutEndParentKeyShare);
    if (r != 0) {
        Wireless_DebugPrintf(data_021362c4, data_02135504,
                             (r >= 0 && r < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[r]
                                                                                              : data_02134d30);
        if (gWhSysState != 9) {
            data_0213fcd4 = r;
        }
        return 0;
    }
    return 1;
}

static inline s32 EndChild(void) {
    s32 r;

    Wireless_DebugPrintf(data_02136350, data_02134f8c, WH_GetSystemState());
    data_0213fcd4 = 0;
    gWhStep       = 0xe;
    WH_ChangeSysState(3);
    r = WM_EndMP(WH_StateOutEndChildMP);
    if (r == 0) {
        return WH_StateInEndChild();
    }
    if (r != 2) {
        Wireless_DebugPrintf(data_02136338);
        Wireless_DebugPrintf(data_02136324, data_02134f8c, WH_GetWMErrCodeName(r));
        WH_SetError(r);
        return 0;
    }
    Wireless_WaitForStep(0xf);
    if (data_0213fcd4 == 0) {
        Wireless_DebugPrintf(data_02136308);
        return WH_StateInEndChild();
    }
    Wireless_DebugPrintf(data_021362ec);
    return 0;
}

static inline s32 EndKeySharing(void) {
    s32 r;

    Wireless_DebugPrintf(data_02135d78, data_02135574);
    gWhStep = 0x12;
    r       = WM_EndKeySharing(WH_StateOutEndParentKeyShare);
    if (r != 0) {
        Wireless_DebugPrintf(data_02135d64, data_02135574,
                             (r >= 0 && r < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[r]
                                                                                              : data_02134d30);
        if (gWhSysState != 9) {
            data_0213fcd4 = r;
        }
        ChangeState(9);
        return 0;
    }
    return 1;
}

static inline s32 EndParent(void) {
    s32 r;

    Wireless_DebugPrintf(data_02135e38, data_021350c4, WH_GetSystemState());
    gWhStep       = 0x14;
    data_0213fcd4 = 0;
    WH_ChangeSysState(3);
    r = WM_EndMP(WH_StateOutEndParentMP);
    if (r == 0) {
        return WH_StateInEndParent();
    }
    if (r != 2) {
        Wireless_DebugPrintf(data_02135e20);
        Wireless_DebugPrintf(data_02135e0c, data_021350c4, WH_GetWMErrCodeName(r));
        WH_SetError(r);
        return 0;
    }
    Wireless_WaitForStep(0x15);
    if (data_0213fcd4 == 0) {
        Wireless_DebugPrintf(data_02135df0);
        return WH_StateInEndParent();
    }
    Wireless_DebugPrintf(data_02135dd4);
    return 0;
}

/* Ends communication according to state and mode (scan, client, host, sharing) to go back to idle; also empties
 * the host list. */
s32 WH_Finalize(void) {
    if (gWhSysState == 1) {
        Wireless_DebugPrintf(data_021357d4);
        return 1;
    }
    gHostList.clear();
    if (gWhSysState == 2) {
        return EndScan();
    }
    if (gWhSysState != 6 && gWhSysState != 5 && gWhSysState != 4) {
        Wireless_DebugPrintf(data_021357f0);
        return WH_Reset();
    }
    switch (data_0213fcd0) {
        case 3:
            return EndDataSharing();
        case 1:
        case 5:
            Wireless_DebugPrintf(data_02135800);
            return EndChild();
        case 2:
            return EndKeySharing();
        case 0:
        case 4:
            return EndParent();
    }
    Wireless_DebugPrintf(data_02135818);
    return 0;
}
}
