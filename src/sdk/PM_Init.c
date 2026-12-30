/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* PM_Initialize from https://github.com/RonyxDumb/mkds src/arm9/021500a0_PM_Initialize.c (license: none), reused by
 * tools/donor_match.py */
extern unsigned short data_02148024;
extern int gPmWork[2];
extern short data_02148060;
extern char data_0214804c;
extern int data_02148034;
extern void PMi_CommonCallback(void);
extern void PXI_Init(void);
extern int PXI_IsCallbackReady(int bit, int word);
extern void PXI_SetFifoRecvCallback(int a, void *b);
extern void OS_InitMutex(char *p);

/* Library function: initializes power management. */
#pragma opt_strength_reduction off
void PM_Init(void) {
    int i;
    if (data_02148024 != 0) {
        return;
    }
    data_02148024 = 1;
    gPmWork[0]    = 0;
    gPmWork[1]    = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(8, 1) == 0)
        ;
    PXI_SetFifoRecvCallback(8, (void *) PMi_CommonCallback);
    for (i = 0; i < 4; i++) {
        *(short *) ((char *) &data_02148060 + (i << 3)) = 0;
    }
    OS_InitMutex(&data_0214804c);
    data_02148034 = *(int *) 0x27ffc3c;
}
