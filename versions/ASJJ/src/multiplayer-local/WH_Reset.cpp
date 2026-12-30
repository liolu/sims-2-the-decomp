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
extern s32 data_0213fcd4;
extern s32 gWhTimeout;
extern char data_02135b64[];
extern char data_02134d6c[];
extern char data_02135b48[];
extern char data_02135b34[];
extern char data_02135b18[];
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

/* Resets the wireless module, empties the host list and waits for completion; used when a normal stop fails. */
s32 WH_Reset(void) {
    s32 result;
    s32 retries;

    gHostList.clear();
    gWhSysState   = 0;
    data_0213fcd4 = 0;
    Wireless_DebugPrintf(data_02135b64, data_02134d6c, gWhSysState);
    gWhStep       = 0x1c;
    data_0213fcd4 = 0;
    result        = WM_Reset(WH_StateOutReset);
    if (result != 2) {
        Wireless_PrintErrorCode();
        Wireless_DebugPrintf(data_02135b48);
        Wireless_DebugPrintf(data_02135b34, data_02134d6c,
                             (result >= 0 && result < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[result]
                                                                                                        : data_02134d30);
        if (gWhSysState != 9) {
            data_0213fcd4 = result;
        }
        ChangeState(9);
        return 0;
    }
    retries = gWhTimeout;
    while (gWhStep != 0x1d && data_0213fcd4 == 0 && retries > 0) {
        OS_SpinWait(0x101d0);
        gWhStep;
        retries--;
    }
    if (data_0213fcd4 == 0) {
        ChangeState(3);
        return 1;
    }
    Wireless_DebugPrintf(data_02135b18);
    return 0;
}
}
