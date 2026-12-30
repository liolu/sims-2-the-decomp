/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_020119c8 from projets/code-lyoko/src/donor/func_020119c8.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned long u32;
typedef int BOOL;
typedef void (*PMCallback)(u32 result, void *arg);
extern u32 PM_SendUtilityCommandAsync(u32 number, PMCallback callback, void *arg);
extern void PMi_SendPxiData(u32 data);
typedef struct {
    BOOL lock;
    PMCallback callback;
    void *callbackArg;
    void *work;
} PMiWork;
inline u32 PMi_MakeData1(u32 bit, u32 seq, u32 command, u32 data) {
    return (bit) | ((seq) << 16) | ((command) << 8) | ((data) & 0xff);
}
inline u32 PMi_MakeData2(u32 bit, u32 seq, u32 data) {
    return (bit) | ((seq) << 16) | ((data) & 0xffff);
}
extern BOOL PMi_Lock(void);
extern PMiWork gPmWork;
extern BOOL PMi_Lock(void);

/* Library function: sends a power management utility command. */
u32 PM_SendUtilityCommandAsync(u32 number, PMCallback callback, void *arg) {
    u32 pxi_send_data;

    if (!PMi_Lock()) {
        return 1;
    }

    do {
        gPmWork.callback    = (callback);
        gPmWork.callbackArg = (arg);
    } while (0);

    pxi_send_data = PMi_MakeData1(0x02000000, 0, 0x0063, number >> 16);
    PMi_SendPxiData(pxi_send_data);

    pxi_send_data = PMi_MakeData2(0x01000000, 1, number);
    PMi_SendPxiData(pxi_send_data);

    return 0;
}
extern void PMi_SendPxiData(u32 data);
