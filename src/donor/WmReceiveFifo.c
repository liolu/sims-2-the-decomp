/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02063cf8 from https://github.com/chasmlol/nintendogs-decomp src/arm9/func_02063cf8.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef int BOOL;
typedef void (*WMCallbackFunc)(void *arg);
typedef struct {
    u8 pad[0x46];
    u16 mp_recvBufSize;
} WMStatus;
typedef struct {
    u32 WM7;
    WMStatus *status;
    u32 pad8;
    u32 *fifo9to7;
    u32 *fifo7to9;
    u16 dmaNo;
    u16 scanOnlyFlag;
    WMCallbackFunc CallbackTable[41];
    WMCallbackFunc indCallback;
    WMCallbackFunc portCallbackTable[16];
    void *portCallbackArgument[16];
} WMArm9Buf;
typedef struct {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
} WMCallback;
typedef struct {
    u16 apiid;
    u16 errcode;
    u16 state;
    u16 reserved;
    void *recvBuf;
} WMStartMPCallback;
typedef struct {
    u16 apiid;
    u16 errcode;
    u16 state;
    u16 port;
    void *recvBuf;
    u16 *data;
    u16 length;
    u16 aid;
    u8 macAddress[6];
    u16 seqNo;
    void *arg;
    u16 myAid;
    u16 connectedAidBitmap;
    u8 ssid[24];
} WMPortRecvCallback;
typedef struct {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
    u8 pad[0x14];
    WMCallbackFunc callback;
} WMPortSendCallback;
typedef struct {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
    u16 state;
    u8 macAddress[6];
    u16 aid;
    u16 reason;
    u8 ssid[24];
} WMStartParentCallback;
typedef struct {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
    u16 state;
    u8 macAddress[6];
    u16 aid;
    u16 reason;
} WMStartConnectCallback;
extern WMArm9Buf *gWmArm9Buf;
extern u16 data_02148a88;
extern WMPortRecvCallback data_02148acc;
extern void DC_InvalidateRange(const void *addr, u32 size);
extern void DC_StoreRange(const void *addr, u32 size);
extern s32 WM_Finish(void);
extern void WmClearFifoRecvFlag(void);
extern void OS_Terminate(void);
extern void MI_CpuCopy8(const void *src, void *dest, u32 size);
extern void MIi_CpuCopy16(const void *src, void *dest, u32 size);
extern void MIi_CpuClear16(u16 data, void *dest, u32 size);
static inline void MI_CpuFill16(void *dest, u16 data, u32 size) {
    MIi_CpuClear16(*(u16 *) &data, dest, size);
}
static inline void MI_CpuClear16(void *dest, u32 size) {
    MI_CpuFill16(dest, 0, size);
}

/* Library function: receives the wireless messages from the other processor. */
void WmReceiveFifo(u32 tag, u32 fifo_buf_adr, BOOL err) {
    WMCallback *callback_p = (WMCallback *) fifo_buf_adr;

    if (err) {
        return;
    }

    DC_InvalidateRange(gWmArm9Buf->fifo7to9, 256);
    if (!gWmArm9Buf->scanOnlyFlag) {
        DC_InvalidateRange(gWmArm9Buf->status, 2048);
    }
    if ((u32) callback_p != (u32) gWmArm9Buf->fifo7to9) {
        DC_InvalidateRange(callback_p, 256);
    }

    if (callback_p->apiid >= 41) {
        if (callback_p->apiid == 0x80) {
            if (callback_p->errcode == 19) {
                OS_Terminate();
            }
            if (gWmArm9Buf->indCallback != ((void *) 0)) {
                gWmArm9Buf->indCallback(callback_p);
            }
        } else if (callback_p->apiid == 0x82) {
            WMPortRecvCallback *cb_Port = (WMPortRecvCallback *) callback_p;
            if (gWmArm9Buf->portCallbackTable[cb_Port->port] != ((void *) 0)) {
                cb_Port->arg = gWmArm9Buf->portCallbackArgument[cb_Port->port];
                DC_InvalidateRange(cb_Port->recvBuf, gWmArm9Buf->status->mp_recvBufSize);
                (gWmArm9Buf->portCallbackTable[cb_Port->port])(cb_Port);
            }
        } else if (callback_p->apiid == 0x81) {
            WMPortSendCallback *cb_Port = (WMPortSendCallback *) callback_p;
            callback_p->apiid           = 15;
            if (cb_Port->callback != ((void *) 0)) {
                (cb_Port->callback)(cb_Port);
            }
        }
    } else {
        if (callback_p->apiid == 14) {
            WMStartMPCallback *cb_StartMP = (WMStartMPCallback *) callback_p;
            if (cb_StartMP->state == 11 || cb_StartMP->state == 12) {
                if (cb_StartMP->errcode == 0) {
                    DC_InvalidateRange(cb_StartMP->recvBuf, gWmArm9Buf->status->mp_recvBufSize);
                }
            }
        }

        if (callback_p->apiid == 2 && callback_p->errcode == 0) {
            WMCallbackFunc cb = gWmArm9Buf->CallbackTable[callback_p->apiid];
            (void) WM_Finish();
            if (cb != ((void *) 0)) {
                cb(callback_p);
            }
            return;
        }

        if (gWmArm9Buf->CallbackTable[callback_p->apiid] != ((void *) 0)) {
            (gWmArm9Buf->CallbackTable[callback_p->apiid])(callback_p);
            if (!data_02148a88) {
                return;
            }
        }

        if (callback_p->apiid == 8 || callback_p->apiid == 12) {
            u16 state;
            u16 aid;
            u16 myAid;
            u8 *macAddress;
            u8 *ssid;

            if (callback_p->apiid == 8) {
                WMStartParentCallback *cb = (WMStartParentCallback *) callback_p;
                macAddress                = cb->macAddress;
                ssid                      = cb->ssid;
                state                     = cb->state;
                aid                       = cb->aid;
                myAid                     = 0;
            } else if (callback_p->apiid == 12) {
                WMStartConnectCallback *cb = (WMStartConnectCallback *) callback_p;
                aid                        = 0;
                state                      = cb->state;
                myAid                      = cb->aid;
                ssid                       = ((void *) 0);
                macAddress                 = cb->macAddress;
            }
            if (state == 7 || state == 9) {
                u16 i;
                data_02148acc.apiid   = 0x82;
                data_02148acc.errcode = 0;
                data_02148acc.state   = state;
                data_02148acc.recvBuf = ((void *) 0);
                data_02148acc.data    = ((void *) 0);
                data_02148acc.length  = 0;
                data_02148acc.aid     = aid;
                data_02148acc.myAid   = myAid;
                data_02148acc.seqNo   = 0xffff;
                MI_CpuCopy8(macAddress, data_02148acc.macAddress, 6);
                if (ssid != ((void *) 0)) {
                    MIi_CpuCopy16(ssid, data_02148acc.ssid, 24);
                } else {
                    MI_CpuClear16(data_02148acc.ssid, 24);
                }
                for (i = 0; i < 16; i++) {
                    data_02148acc.port = i;
                    if (gWmArm9Buf->portCallbackTable[i] != ((void *) 0)) {
                        data_02148acc.arg = gWmArm9Buf->portCallbackArgument[i];
                        (gWmArm9Buf->portCallbackTable[i])(&data_02148acc);
                    }
                }
            }
        }
    }

    DC_InvalidateRange(gWmArm9Buf->fifo7to9, 256);
    WmClearFifoRecvFlag();
    if ((u32) callback_p != (u32) gWmArm9Buf->fifo7to9) {
        callback_p->apiid |= 0x8000;
        DC_StoreRange(callback_p, 256);
    }
}
