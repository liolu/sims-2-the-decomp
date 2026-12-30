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
extern s32 data_021401ac;
extern s32 gWhTimeout;
extern u32 data_021401a8;
extern char data_02135ce8[];
extern char data_021364d8[];
extern char data_02135344[];
extern char data_021364c4[];
extern char data_02135d04[];
extern char data_021367ec[];
extern char data_02135a18[];
extern char data_021367d8[];
extern char data_02135d14[];
extern char data_02136864[];
extern char data_021354a0[];
extern char data_0213684c[];
extern char data_02136838[];
extern char data_0213681c[];
extern char data_02136800[];
extern char data_0213628c[];
extern char data_02135a88[];
extern char data_02136278[];
extern char data_0213634c[];
extern char data_021355d8[];
extern char data_02136334[];
extern char data_02136320[];
extern char data_02136304[];
extern char data_021362e8[];
extern char data_02135d2c[];
extern char *data_02135b84[];
extern char data_02135c6c[];
extern char data_02135c74[];
extern char *data_02135bac[23];
extern char data_02135244[];

static inline void ChangeState(s32 s) {
    Wireless_DebugPrintf(data_02135c6c, data_02135b84[gWhSysState]);
    gWhSysState = s;
    Wireless_DebugPrintf(data_02135c74, data_02135b84[gWhSysState]);
}

static inline s32 EndScan(void) {
    s32 r;
    s32 n;

    if (gWhSysState != 2) {
        return 1;
    }
    ChangeState(3);
    Wireless_DebugPrintf(data_021364d8, data_02135344, gWhSysState);
    gWhStep       = 0x16;
    data_021401ac = 0;
    r             = WM_EndScan(WH_StateOutEndScan);
    if (r == 0) {
        return 1;
    }
    if (r != 2) {
        Wireless_DebugPrintf(data_021364c4, data_02135344,
                             (r >= 0 && r < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[r]
                                                                                              : data_02135244);
        if (gWhSysState != 9) {
            data_021401ac = r;
        }
        return 0;
    }
    n = gWhTimeout;
    while (gWhStep != 0x17 && data_021401ac == 0 && n > 0) {
        OS_SpinWait(0x101d0);
        gWhStep;
        n--;
    }
    return data_021401ac == 0;
}

static inline s32 EndDataSharing(void) {
    s32 r;

    Wireless_DebugPrintf(data_021367ec, data_02135a18);
    gWhStep = 0x26;
    if (gWhSysState != 6) {
        return 0;
    }
    ChangeState(3);
    r = WM_EndKeySharing(WH_StateOutEndParentKeyShare);
    if (r != 0) {
        Wireless_DebugPrintf(data_021367d8, data_02135a18,
                             (r >= 0 && r < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[r]
                                                                                              : data_02135244);
        if (gWhSysState != 9) {
            data_021401ac = r;
        }
        return 0;
    }
    return 1;
}

static inline s32 EndChild(void) {
    s32 r;

    Wireless_DebugPrintf(data_02136864, data_021354a0, WH_GetSystemState());
    data_021401ac = 0;
    gWhStep       = 0xe;
    WH_ChangeSysState(3);
    r = WM_EndMP(WH_StateOutEndChildMP);
    if (r == 0) {
        return WH_StateInEndChild();
    }
    if (r != 2) {
        Wireless_DebugPrintf(data_0213684c);
        Wireless_DebugPrintf(data_02136838, data_021354a0, WH_GetWMErrCodeName(r));
        WH_SetError(r);
        return 0;
    }
    Wireless_WaitForStep(0xf);
    if (data_021401ac == 0) {
        Wireless_DebugPrintf(data_0213681c);
        return WH_StateInEndChild();
    }
    Wireless_DebugPrintf(data_02136800);
    return 0;
}

static inline s32 EndKeySharing(void) {
    s32 r;

    Wireless_DebugPrintf(data_0213628c, data_02135a88);
    gWhStep = 0x12;
    r       = WM_EndKeySharing(WH_StateOutEndParentKeyShare);
    if (r != 0) {
        Wireless_DebugPrintf(data_02136278, data_02135a88,
                             (r >= 0 && r < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[r]
                                                                                              : data_02135244);
        if (gWhSysState != 9) {
            data_021401ac = r;
        }
        ChangeState(9);
        return 0;
    }
    return 1;
}

static inline s32 EndParent(void) {
    s32 r;

    Wireless_DebugPrintf(data_0213634c, data_021355d8, WH_GetSystemState());
    gWhStep       = 0x14;
    data_021401ac = 0;
    WH_ChangeSysState(3);
    r = WM_EndMP(WH_StateOutEndParentMP);
    if (r == 0) {
        return WH_StateInEndParent();
    }
    if (r != 2) {
        Wireless_DebugPrintf(data_02136334);
        Wireless_DebugPrintf(data_02136320, data_021355d8, WH_GetWMErrCodeName(r));
        WH_SetError(r);
        return 0;
    }
    Wireless_WaitForStep(0x15);
    if (data_021401ac == 0) {
        Wireless_DebugPrintf(data_02136304);
        return WH_StateInEndParent();
    }
    Wireless_DebugPrintf(data_021362e8);
    return 0;
}

/* Ends communication according to state and mode (scan, client, host, sharing) to go back to idle; also empties
 * the host list. */
s32 WH_Finalize(void) {
    if (gWhSysState == 1) {
        Wireless_DebugPrintf(data_02135ce8);
        return 1;
    }
    gHostList.clear();
    if (gWhSysState == 2) {
        return EndScan();
    }
    if (gWhSysState != 6 && gWhSysState != 5 && gWhSysState != 4) {
        Wireless_DebugPrintf(data_02135d04);
        return WH_Reset();
    }
    switch (data_021401a8) {
        case 3:
            return EndDataSharing();
        case 1:
        case 5:
            Wireless_DebugPrintf(data_02135d14);
            return EndChild();
        case 2:
            return EndKeySharing();
        case 0:
        case 4:
            return EndParent();
    }
    Wireless_DebugPrintf(data_02135d2c);
    return 0;
}
}
