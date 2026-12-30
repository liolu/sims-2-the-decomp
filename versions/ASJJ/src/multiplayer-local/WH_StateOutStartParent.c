/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Msg {
    u16 api;
    u16 err;
    u8 pad4[4];
    u16 state;
    u8 padA[6];
    u16 aid;
} Msg;

typedef s32 (*Callback)(Msg *);

typedef enum State {
    STATE_0,
    STATE_4 = 4,
    STATE_5,
    STATE_6,
    STATE_9 = 9
} State;

void Wireless_DebugPrintf(const char *fmt, ...);
s32 WM_Disconnect(void *cb, u16 aid);
s32 WM_StartMPEx(void *cb, void *recv, u16 recvSize, void *send, u16 sendSize, u16 freq, u16 retry, s32 a, s32 b, s32 c,
                 s32 d);
void WH_StateOutStartParentMP(void *);
extern State gWhSysState;
extern s32 data_0213fcd4;
extern s32 gWhStep;
extern s32 data_0213fcc0;
extern s32 data_0213fccc;
extern void *data_0213fcb0;
extern void *data_0213fca8;
extern Callback data_0213fcdc;
extern u16 data_0213fca4;
extern const char *data_02135670[];
extern const char *data_02135698[23];
extern const char data_02134d30[];
extern const char data_021350f4[];
extern const char data_021352bc[];
extern const char data_02135758[];
extern const char data_02135760[];
extern const char data_02135c18[];
extern const char data_02135c38[];
extern const char data_02135c64[];
extern const char data_02135c78[];
extern const char data_02135c8c[];
extern const char data_02135ca0[];

static inline const char *ErrStr(s32 e) {
    if (e >= 0 && (u32) e < 0x17) {
        return data_02135698[e];
    }
    return data_02134d30;
}

static inline void SetErr(s32 e) {
    if (gWhSysState != 9) {
        data_0213fcd4 = e;
    }
}

static inline void SetState(State n) {
    Wireless_DebugPrintf(data_02135758, data_02135670[gWhSysState]);
    gWhSysState = n;
    Wireless_DebugPrintf(data_02135760, data_02135670[gWhSysState]);
}

static inline s32 StartMP(void) {
    s32 r;

    Wireless_DebugPrintf(data_02135ca0, data_021352bc, gWhSysState);
    gWhStep = 0x2d;
    if ((u32) (gWhSysState - 4) <= 2) {
        return 1;
    }
    SetState(STATE_4);
    r = WM_StartMPEx(WH_StateOutStartParentMP, data_0213fcb0, data_0213fccc, data_0213fca8, data_0213fcc0, 1, 0, 0, 0, 0, 0);
    if (r != 2) {
        Wireless_DebugPrintf(data_02135c8c, data_021352bc, ErrStr(r));
        SetErr(r);
        return 0;
    }
    return 1;
}

/* Host callback: adds or removes clients from the connection mask and starts the data exchanges. */
void WH_StateOutStartParent(Msg *msg) {
    u16 bit = 1 << msg->aid;
    s32 result;

    if (msg->err != 0) {
        Wireless_DebugPrintf(data_02135c78, data_021350f4, ErrStr(msg->err));
        SetErr(msg->err);
        SetState(STATE_9);
        return;
    }
    switch (msg->state) {
        case 7:
            if (data_0213fcdc != 0 && data_0213fcdc(msg) == 0) {
                result = WM_Disconnect(0, msg->aid);
                if (result != 2) {
                    Wireless_DebugPrintf(data_02135c64, data_021350f4, ErrStr(result));
                    SetErr(result);
                    SetState(STATE_9);
                }
            } else {
                data_0213fca4 |= bit;
            }
            break;
        case 9:
            Wireless_DebugPrintf(data_02135c38, msg->aid);
            data_0213fca4 &= ~bit;
            break;
        case 0:
            if (StartMP() == 0) {
                SetState(STATE_9);
            }
            break;
        case 2:
            break;
        default:
            Wireless_DebugPrintf(data_02135c18, msg->state);
            break;
    }
    gWhStep = 0x29;
}
