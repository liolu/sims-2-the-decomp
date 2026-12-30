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
extern s32 data_0214006c;
extern s32 gWhTimeout;
extern u32 data_02140068;
extern char data_02135ba8[];
extern char data_02136398[];
extern char data_02135204[];
extern char data_02136384[];
extern char data_02135bc4[];
extern char data_021366ac[];
extern char data_021358d8[];
extern char data_02136698[];
extern char data_02135bd4[];
extern char data_02136724[];
extern char data_02135360[];
extern char data_0213670c[];
extern char data_021366f8[];
extern char data_021366dc[];
extern char data_021366c0[];
extern char data_0213614c[];
extern char data_02135948[];
extern char data_02136138[];
extern char data_0213620c[];
extern char data_02135498[];
extern char data_021361f4[];
extern char data_021361e0[];
extern char data_021361c4[];
extern char data_021361a8[];
extern char data_02135bec[];
extern char *data_02135a44[];
extern char data_02135b2c[];
extern char data_02135b34[];
extern char *data_02135a6c[23];
extern char data_02135104[];

static inline void ChangeState(s32 s) {
    Wireless_DebugPrintf(data_02135b2c, data_02135a44[gWhSysState]);
    gWhSysState = s;
    Wireless_DebugPrintf(data_02135b34, data_02135a44[gWhSysState]);
}

static inline s32 EndScan(void) {
    s32 r;
    s32 n;

    if (gWhSysState != 2) {
        return 1;
    }
    ChangeState(3);
    Wireless_DebugPrintf(data_02136398, data_02135204, gWhSysState);
    gWhStep       = 0x16;
    data_0214006c = 0;
    r             = WM_EndScan(WH_StateOutEndScan);
    if (r == 0) {
        return 1;
    }
    if (r != 2) {
        Wireless_DebugPrintf(data_02136384, data_02135204,
                             (r >= 0 && r < sizeof(data_02135a6c) / sizeof(data_02135a6c[0])) ? data_02135a6c[r]
                                                                                              : data_02135104);
        if (gWhSysState != 9) {
            data_0214006c = r;
        }
        return 0;
    }
    n = gWhTimeout;
    while (gWhStep != 0x17 && data_0214006c == 0 && n > 0) {
        OS_SpinWait(0x101d0);
        gWhStep;
        n--;
    }
    return data_0214006c == 0;
}

static inline s32 EndDataSharing(void) {
    s32 r;

    Wireless_DebugPrintf(data_021366ac, data_021358d8);
    gWhStep = 0x26;
    if (gWhSysState != 6) {
        return 0;
    }
    ChangeState(3);
    r = WM_EndKeySharing(WH_StateOutEndParentKeyShare);
    if (r != 0) {
        Wireless_DebugPrintf(data_02136698, data_021358d8,
                             (r >= 0 && r < sizeof(data_02135a6c) / sizeof(data_02135a6c[0])) ? data_02135a6c[r]
                                                                                              : data_02135104);
        if (gWhSysState != 9) {
            data_0214006c = r;
        }
        return 0;
    }
    return 1;
}

static inline s32 EndChild(void) {
    s32 r;

    Wireless_DebugPrintf(data_02136724, data_02135360, WH_GetSystemState());
    data_0214006c = 0;
    gWhStep       = 0xe;
    WH_ChangeSysState(3);
    r = WM_EndMP(WH_StateOutEndChildMP);
    if (r == 0) {
        return WH_StateInEndChild();
    }
    if (r != 2) {
        Wireless_DebugPrintf(data_0213670c);
        Wireless_DebugPrintf(data_021366f8, data_02135360, WH_GetWMErrCodeName(r));
        WH_SetError(r);
        return 0;
    }
    Wireless_WaitForStep(0xf);
    if (data_0214006c == 0) {
        Wireless_DebugPrintf(data_021366dc);
        return WH_StateInEndChild();
    }
    Wireless_DebugPrintf(data_021366c0);
    return 0;
}

static inline s32 EndKeySharing(void) {
    s32 r;

    Wireless_DebugPrintf(data_0213614c, data_02135948);
    gWhStep = 0x12;
    r       = WM_EndKeySharing(WH_StateOutEndParentKeyShare);
    if (r != 0) {
        Wireless_DebugPrintf(data_02136138, data_02135948,
                             (r >= 0 && r < sizeof(data_02135a6c) / sizeof(data_02135a6c[0])) ? data_02135a6c[r]
                                                                                              : data_02135104);
        if (gWhSysState != 9) {
            data_0214006c = r;
        }
        ChangeState(9);
        return 0;
    }
    return 1;
}

static inline s32 EndParent(void) {
    s32 r;

    Wireless_DebugPrintf(data_0213620c, data_02135498, WH_GetSystemState());
    gWhStep       = 0x14;
    data_0214006c = 0;
    WH_ChangeSysState(3);
    r = WM_EndMP(WH_StateOutEndParentMP);
    if (r == 0) {
        return WH_StateInEndParent();
    }
    if (r != 2) {
        Wireless_DebugPrintf(data_021361f4);
        Wireless_DebugPrintf(data_021361e0, data_02135498, WH_GetWMErrCodeName(r));
        WH_SetError(r);
        return 0;
    }
    Wireless_WaitForStep(0x15);
    if (data_0214006c == 0) {
        Wireless_DebugPrintf(data_021361c4);
        return WH_StateInEndParent();
    }
    Wireless_DebugPrintf(data_021361a8);
    return 0;
}

/* Ends communication according to state and mode (scan, client, host, sharing) to go back to idle; also empties
 * the host list. */
s32 WH_Finalize(void) {
    if (gWhSysState == 1) {
        Wireless_DebugPrintf(data_02135ba8);
        return 1;
    }
    gHostList.clear();
    if (gWhSysState == 2) {
        return EndScan();
    }
    if (gWhSysState != 6 && gWhSysState != 5 && gWhSysState != 4) {
        Wireless_DebugPrintf(data_02135bc4);
        return WH_Reset();
    }
    switch (data_02140068) {
        case 3:
            return EndDataSharing();
        case 1:
        case 5:
            Wireless_DebugPrintf(data_02135bd4);
            return EndChild();
        case 2:
            return EndKeySharing();
        case 0:
        case 4:
            return EndParent();
    }
    Wireless_DebugPrintf(data_02135bec);
    return 0;
}
}
