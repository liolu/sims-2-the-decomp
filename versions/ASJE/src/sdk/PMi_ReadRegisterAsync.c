/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02010600 from projets/rayman-rr/src/donor/func_02010600.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned short int u16;
typedef unsigned long u32;
typedef int BOOL;
typedef void (*PMCallback)(u32 result, void *arg);
typedef struct {
    u16 flag;
    u16 padding;
    u16 *buffer;
} PMData16;
extern void PMi_SendPxiData(u32 data);
extern u32 PMi_ReadRegisterAsync(u16 registerAddr, u16 *buffer, PMCallback callback, void *arg);
extern const u16(*ctrdgi_fl_maxtime);
typedef struct {
    BOOL lock;
    PMCallback callback;
    void *callbackArg;
    void *work;
} PMiWork;
inline u32 PMi_MakeData1(u32 bit, u32 seq, u32 command, u32 data) {
    return (bit) | ((seq) << 16) | ((command) << 8) | ((data) & 0xff);
}
extern BOOL PMi_Lock(void);
extern PMiWork gPmWork;
extern PMData16 data_02147f20[5];
extern BOOL PMi_Lock(void);

/* Library function: reads a power management register asynchronously. */
u32 PMi_ReadRegisterAsync(u16 registerAddr, u16 *buffer, PMCallback callback, void *arg) {
    u32 pxi_send_data;

    if (!PMi_Lock()) {
        return 1;
    }

    do {
        gPmWork.callback    = (callback);
        gPmWork.callbackArg = (arg);
    } while (0);

    data_02147f20[registerAddr].flag   = 0;
    data_02147f20[registerAddr].buffer = buffer;

    pxi_send_data = PMi_MakeData1(0x02000000 | 0x01000000, 0, 0x0065, registerAddr);
    PMi_SendPxiData(pxi_send_data);

    return 0;
}
extern void PMi_SendPxiData(u32 data);
