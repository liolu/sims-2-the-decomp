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
s32 WM_Reset(void (*cb)(void *));
void OS_SpinWait(s32);
void WH_StateOutReset(void *);
void Wireless_PrintErrorCode(void);

extern EntryVec gHostList;
extern s32 gWhSysState;
extern volatile s32 gWhStep;
extern s32 data_021401ac;
extern s32 gWhTimeout;
extern char data_02136078[];
extern char data_02135280[];
extern char data_0213605c[];
extern char data_02136048[];
extern char data_0213602c[];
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

/* Resets the wireless module, empties the host list and waits for completion; used when a normal stop fails. */
s32 WH_Reset(void) {
    s32 result;
    s32 retries;

    gHostList.clear();
    gWhSysState   = 0;
    data_021401ac = 0;
    Wireless_DebugPrintf(data_02136078, data_02135280, gWhSysState);
    gWhStep       = 0x1c;
    data_021401ac = 0;
    result        = WM_Reset(WH_StateOutReset);
    if (result != 2) {
        Wireless_PrintErrorCode();
        Wireless_DebugPrintf(data_0213605c);
        Wireless_DebugPrintf(data_02136048, data_02135280,
                             (result >= 0 && result < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[result]
                                                                                                        : data_02135244);
        if (gWhSysState != 9) {
            data_021401ac = result;
        }
        ChangeState(9);
        return 0;
    }
    retries = gWhTimeout;
    while (gWhStep != 0x1d && data_021401ac == 0 && retries > 0) {
        OS_SpinWait(0x101d0);
        gWhStep;
        retries--;
    }
    if (data_021401ac == 0) {
        ChangeState(3);
        return 1;
    }
    Wireless_DebugPrintf(data_0213602c);
    return 0;
}
}
