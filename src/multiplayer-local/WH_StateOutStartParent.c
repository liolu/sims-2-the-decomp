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
extern s32 data_021401ac;
extern s32 gWhStep;
extern s32 data_02140198;
extern s32 data_021401a4;
extern void *data_02140188;
extern void *data_02140180;
extern Callback data_021401b4;
extern u16 data_0214017c;
extern const char *data_02135b84[];
extern const char *data_02135bac[23];
extern const char data_02135244[];
extern const char data_02135608[];
extern const char data_021357d0[];
extern const char data_02135c6c[];
extern const char data_02135c74[];
extern const char data_0213612c[];
extern const char data_0213614c[];
extern const char data_02136178[];
extern const char data_0213618c[];
extern const char data_021361a0[];
extern const char data_021361b4[];

static inline const char *ErrStr(s32 e) {
    if (e >= 0 && (u32) e < 0x17) {
        return data_02135bac[e];
    }
    return data_02135244;
}

static inline void SetErr(s32 e) {
    if (gWhSysState != 9) {
        data_021401ac = e;
    }
}

static inline void SetState(State n) {
    Wireless_DebugPrintf(data_02135c6c, data_02135b84[gWhSysState]);
    gWhSysState = n;
    Wireless_DebugPrintf(data_02135c74, data_02135b84[gWhSysState]);
}

static inline s32 StartMP(void) {
    s32 r;

    Wireless_DebugPrintf(data_021361b4, data_021357d0, gWhSysState);
    gWhStep = 0x2d;
    if ((u32) (gWhSysState - 4) <= 2) {
        return 1;
    }
    SetState(STATE_4);
    r = WM_StartMPEx(WH_StateOutStartParentMP, data_02140188, data_021401a4, data_02140180, data_02140198, 1, 0, 0, 0, 0, 0);
    if (r != 2) {
        Wireless_DebugPrintf(data_021361a0, data_021357d0, ErrStr(r));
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
        Wireless_DebugPrintf(data_0213618c, data_02135608, ErrStr(msg->err));
        SetErr(msg->err);
        SetState(STATE_9);
        return;
    }
    switch (msg->state) {
        case 7:
            if (data_021401b4 != 0 && data_021401b4(msg) == 0) {
                result = WM_Disconnect(0, msg->aid);
                if (result != 2) {
                    Wireless_DebugPrintf(data_02136178, data_02135608, ErrStr(result));
                    SetErr(result);
                    SetState(STATE_9);
                }
            } else {
                data_0214017c |= bit;
            }
            break;
        case 9:
            Wireless_DebugPrintf(data_0213614c, msg->aid);
            data_0214017c &= ~bit;
            break;
        case 0:
            if (StartMP() == 0) {
                SetState(STATE_9);
            }
            break;
        case 2:
            break;
        default:
            Wireless_DebugPrintf(data_0213612c, msg->state);
            break;
    }
    gWhStep = 0x29;
}
