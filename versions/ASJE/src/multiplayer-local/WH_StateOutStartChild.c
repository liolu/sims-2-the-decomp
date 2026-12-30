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
extern s32 data_0214006c;
extern s32 gWhStep;
extern s32 data_02140058;
extern s32 data_02140064;
extern s32 data_02140048;
extern s32 data_02140040;
extern u8 data_02140024;
extern u16 data_0214002c;
extern u16 data_0214003c;
extern s32 data_02135a44[];
extern s32 data_02135a6c[];
extern s32 data_02135ac8[];
extern u8 data_02135104[];
extern u8 data_02135480[];
extern u8 data_021355b8[];
extern u8 data_02135b2c[];
extern u8 data_02135b34[];
extern u8 data_02136454[];
extern u8 data_0213646c[];
extern u8 data_02136488[];
extern u8 data_0213649c[];
extern u8 data_021364bc[];
extern u8 data_021364e4[];
extern u8 data_02136510[];
extern u8 data_02136540[];
extern u8 data_02136554[];
extern u8 data_02136568[];
extern u8 data_0213657c[];

typedef enum {
    STATE_3 = 3,
    STATE_4 = 4,
    STATE_8 = 8,
    STATE_9 = 9
} State;

static inline void SetState(State state) {
    State next;

    Wireless_DebugPrintf(data_02135b2c, data_02135a44[gWhSysState]);
    next        = state;
    gWhSysState = next;
    Wireless_DebugPrintf(data_02135b34, data_02135a44[next]);
}

static inline void SetError(s32 code) {
    if (gWhSysState != 9) {
        data_0214006c = code;
    }
}

static inline s32 ErrName(s32 c) {
    return (c >= 0 && (u32) c < 0x17) ? data_02135a6c[c] : (s32) data_02135104;
}

static inline s32 TypeName(s32 c) {
    return (c >= 0 && (u32) c < 0x17) ? data_02135ac8[c] : (s32) data_02135104;
}

static inline s32 StartData(void) {
    s32 ret;

    Wireless_DebugPrintf(data_0213657c, data_021355b8, gWhSysState);
    ret = WM_StartMPEx(WH_StateOutStartChildMP, data_02140048, (u16) data_02140064, data_02140040, (u16) data_02140058, 1, 0,
                       0, 0, 0, 0);
    if (ret != 2) {
        Wireless_DebugPrintf(data_02136568, data_021355b8, ErrName(ret));
        SetError(ret);
        return 0;
    }
    return 1;
}

/* Client connect callback: handles successful connection, full game, closed entry and disconnection, then starts
 * the data exchange. */
void WH_StateOutStartChild(ParentEv *event) {
    Wireless_DebugPrintf(data_02136554, data_02135480, gWhSysState);
    if (event->err != 0) {
        Wireless_DebugPrintf(data_02136540, data_02135480, ErrName(event->err));
        SetError(event->err);
        if (event->err == 0xc) {
            Wireless_DebugPrintf(data_02136510);
            SetState(STATE_9);
        } else if (event->err == 0xb) {
            Wireless_DebugPrintf(data_021364e4);
            SetState(STATE_9);
        } else if (event->err == 1) {
            Wireless_DebugPrintf(data_021364bc);
            SetState(STATE_9);
        }
        return;
    }
    switch (event->type) {
        case 8:
            data_02140024 = 1;
            break;
        case 7:
            SetState(STATE_4);
            if (!StartData()) {
                Wireless_DebugPrintf(data_0213649c);
                SetState(STATE_3);
                return;
            }
            data_0214002c = event->aid;
            data_0214003c |= 1 << event->aid;
            data_02140024 = 1;
            break;
        case 6:
            if (event->err != 0) {
                Wireless_DebugPrintf(data_02136488, data_02135480, ErrName(event->err));
                SetError(event->err);
            }
            return;
        case 9:
            Wireless_DebugPrintf(data_0213646c);
            SetState(STATE_8);
            data_0214003c &= ~(1 << event->aid);
            break;
        default:
            Wireless_DebugPrintf(data_02136454, event->type, TypeName(event->type));
            break;
    }
    gWhStep = 0x23;
}
