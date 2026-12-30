/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 unk_00;
    u16 err;
    u8 unk_04[4];
    u16 type;
    u16 aid;
} ParentEv;

void Wireless_DebugPrintf();
s32 WM_StartMPEx();
void WH_StateOutStartChildMP(u8 *arg0);

extern s32 gWhSysState;
extern s32 data_0213fcd4;
extern s32 gWhStep;
extern s32 data_0213fcc0;
extern s32 data_0213fccc;
extern s32 data_0213fcb0;
extern s32 data_0213fca8;
extern u8 data_0213fc8c;
extern u16 data_0213fc94;
extern u16 data_0213fca4;
extern s32 data_02135670[];
extern s32 data_02135698[];
extern s32 data_021356f4[];
extern u8 data_02134d30[];
extern u8 data_021350ac[];
extern u8 data_021351e4[];
extern u8 data_02135758[];
extern u8 data_02135760[];
extern u8 data_02136080[];
extern u8 data_02136098[];
extern u8 data_021360b4[];
extern u8 data_021360c8[];
extern u8 data_021360e8[];
extern u8 data_02136110[];
extern u8 data_0213613c[];
extern u8 data_0213616c[];
extern u8 data_02136180[];
extern u8 data_02136194[];
extern u8 data_021361a8[];

typedef enum {
    STATE_3 = 3,
    STATE_4 = 4,
    STATE_8 = 8,
    STATE_9 = 9
} State;

static inline void SetState(State state) {
    State next;

    Wireless_DebugPrintf(data_02135758, data_02135670[gWhSysState]);
    next        = state;
    gWhSysState = next;
    Wireless_DebugPrintf(data_02135760, data_02135670[next]);
}

static inline void SetError(s32 code) {
    if (gWhSysState != 9) {
        data_0213fcd4 = code;
    }
}

static inline s32 ErrName(s32 c) {
    return (c >= 0 && (u32) c < 0x17) ? data_02135698[c] : (s32) data_02134d30;
}

static inline s32 TypeName(s32 c) {
    return (c >= 0 && (u32) c < 0x17) ? data_021356f4[c] : (s32) data_02134d30;
}

static inline s32 StartData(void) {
    s32 ret;

    Wireless_DebugPrintf(data_021361a8, data_021351e4, gWhSysState);
    ret = WM_StartMPEx(WH_StateOutStartChildMP, data_0213fcb0, (u16) data_0213fccc, data_0213fca8, (u16) data_0213fcc0, 1, 0,
                       0, 0, 0, 0);
    if (ret != 2) {
        Wireless_DebugPrintf(data_02136194, data_021351e4, ErrName(ret));
        SetError(ret);
        return 0;
    }
    return 1;
}

/* Client connect callback: handles successful connection, full game, closed entry and disconnection, then starts
 * the data exchange. */
void WH_StateOutStartChild(ParentEv *event) {
    Wireless_DebugPrintf(data_02136180, data_021350ac, gWhSysState);
    if (event->err != 0) {
        Wireless_DebugPrintf(data_0213616c, data_021350ac, ErrName(event->err));
        SetError(event->err);
        if (event->err == 0xc) {
            Wireless_DebugPrintf(data_0213613c);
            SetState(STATE_9);
        } else if (event->err == 0xb) {
            Wireless_DebugPrintf(data_02136110);
            SetState(STATE_9);
        } else if (event->err == 1) {
            Wireless_DebugPrintf(data_021360e8);
            SetState(STATE_9);
        }
        return;
    }
    switch (event->type) {
        case 8:
            data_0213fc8c = 1;
            break;
        case 7:
            SetState(STATE_4);
            if (!StartData()) {
                Wireless_DebugPrintf(data_021360c8);
                SetState(STATE_3);
                return;
            }
            data_0213fc94 = event->aid;
            data_0213fca4 |= 1 << event->aid;
            data_0213fc8c = 1;
            break;
        case 6:
            if (event->err != 0) {
                Wireless_DebugPrintf(data_021360b4, data_021350ac, ErrName(event->err));
                SetError(event->err);
            }
            return;
        case 9:
            Wireless_DebugPrintf(data_02136098);
            SetState(STATE_8);
            data_0213fca4 &= ~(1 << event->aid);
            break;
        default:
            Wireless_DebugPrintf(data_02136080, event->type, TypeName(event->type));
            break;
    }
    gWhStep = 0x23;
}
