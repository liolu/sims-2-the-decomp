/* compiler: 1.2/sp2p3 */
typedef int s32;
typedef signed char s8;
void Wireless_DebugPrintf(void *, void *, void *);
void OS_SpinWait(s32);
s32 WM_PowerOn(void *);
extern void *data_02134d30;
extern char data_02134de0;
extern void *data_02135698[];
extern char data_02135ac8;
extern char data_02135adc;
extern volatile s8 data_0213fc8c;
extern s32 gWhTimeout;
extern volatile s32 gWhStep;
extern void *gWhSysState;
extern s32 data_0213fcd4;
extern char WH_StateOutPowerOn;

/* Powers on the wireless hardware and waits for completion; returns 1 on success. */
s32 WH_StateInPowerOn(void) {
    void *errName;
    s32 result;
    s32 retries;
    Wireless_DebugPrintf(&data_02135adc, &data_02134de0, gWhSysState);
    gWhStep       = 0x31;
    data_0213fc8c = 0;
    data_0213fcd4 = 0;
    result        = WM_PowerOn(&WH_StateOutPowerOn);
    if (result == 0) {
        return 1;
    }
    if (result != 2) {
        if (result >= 0 && (unsigned) result < 0x17) {
            errName = data_02135698[result];
        } else {
            errName = &data_02134d30;
        }
        Wireless_DebugPrintf(&data_02135ac8, &data_02134de0, errName);
        if ((s32) gWhSysState != 9) {
            data_0213fcd4 = result;
        }
        return 0;
    }
    retries = gWhTimeout;
    while (gWhStep != 0x32 && data_0213fcd4 == 0 && retries > 0) {
        OS_SpinWait(0x101D0);
        gWhStep;
        retries--;
    }
    return data_0213fcd4 == 0;
}
