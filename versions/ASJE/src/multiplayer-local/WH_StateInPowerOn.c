/* compiler: 1.2/sp2p3 */
typedef int s32;
typedef signed char s8;
void Wireless_DebugPrintf(void *, void *, void *);
void OS_SpinWait(s32);
s32 WM_PowerOn(void *);
extern void *data_02135104;
extern char data_021351b4;
extern void *data_02135a6c[];
extern char data_02135e9c;
extern char data_02135eb0;
extern volatile s8 data_02140024;
extern s32 gWhTimeout;
extern volatile s32 gWhStep;
extern void *gWhSysState;
extern s32 data_0214006c;
extern char WH_StateOutPowerOn;

/* Powers on the wireless hardware and waits for completion; returns 1 on success. */
s32 WH_StateInPowerOn(void) {
    void *errName;
    s32 result;
    s32 retries;
    Wireless_DebugPrintf(&data_02135eb0, &data_021351b4, gWhSysState);
    gWhStep       = 0x31;
    data_02140024 = 0;
    data_0214006c = 0;
    result        = WM_PowerOn(&WH_StateOutPowerOn);
    if (result == 0) {
        return 1;
    }
    if (result != 2) {
        if (result >= 0 && (unsigned) result < 0x17) {
            errName = data_02135a6c[result];
        } else {
            errName = &data_02135104;
        }
        Wireless_DebugPrintf(&data_02135e9c, &data_021351b4, errName);
        if ((s32) gWhSysState != 9) {
            data_0214006c = result;
        }
        return 0;
    }
    retries = gWhTimeout;
    while (gWhStep != 0x32 && data_0214006c == 0 && retries > 0) {
        OS_SpinWait(0x101D0);
        gWhStep;
        retries--;
    }
    return data_0214006c == 0;
}
