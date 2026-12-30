/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02065324 from https://github.com/chasmlol/nintendogs-decomp src/arm9/func_02065324.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
extern u8 *WMi_GetSystemWork(void);
extern s32 WMi_CheckStateEx(s32, s32, s32);
extern void DC_InvalidateRange(u8 *, s32);
extern s32 WM_GetMPReceiveBufferSize(void);
extern u32 WM_GetMPSendBufferSize(void);
extern void WMi_SetCallbackTable(s32, u32);
extern s32 WMi_SendCommand(s32, s32, u32, u32, u32, u16, u16, u16, u32, u32, u32, u32);

/* Starts the wireless multiplayer (MP) data exchange with the send and receive buffers and settings received;
 * returns a WM error code. */
s32 WM_StartMPEx(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u16 param_5, u16 param_6, u16 param_7, u32 param_8,
                 u32 param_9, u32 param_10, u32 param_11) {
    u8 *iVar1;
    s32 iVar2;
    s32 t;
    u32 uVar3;
    u32 hw;

    iVar1 = WMi_GetSystemWork();
    iVar2 = WMi_CheckStateEx(2, 7, 8);
    if (iVar2 != 0) {
        return iVar2;
    }
    DC_InvalidateRange((*(u8 **) ((u8 *) (iVar1) + 4)) + 0x184, 2);
    DC_InvalidateRange((*(u8 **) ((u8 *) (iVar1) + 4)) + 0xc2, 2);
    iVar2 = (s32) (*(u8 **) ((u8 *) (iVar1) + 4));
    if (*(u16 *) ((u8 *) iVar2 + 0x184) != 0 && *(u16 *) ((u8 *) iVar2 + 0xc2) != 1) {
        return 3;
    }
    DC_InvalidateRange((u8 *) iVar2 + 0xc, 4);
    if (*(s32 *) ((*(u8 **) ((u8 *) (iVar1) + 4)) + 0xc) == 1) {
        return 3;
    }
    t = WM_GetMPReceiveBufferSize();
    if ((s32) param_3 < t) {
        return 6;
    }
    if ((param_3 & 0x3f) != 0) {
        return 6;
    }
    hw    = param_5;
    uVar3 = WM_GetMPSendBufferSize();
    if ((s32) hw < (s32) uVar3) {
        return 6;
    }
    if ((hw & 0x1f) != 0) {
        return 6;
    }
    WMi_SetCallbackTable(14, param_1);
    t = WMi_SendCommand(14, 10, param_2, param_3 >> 1, param_4, param_5, param_6, param_7, param_8, param_9, param_10,
                        param_11);
    if (t == 0) {
        t = 2;
    }
    return t;
}
