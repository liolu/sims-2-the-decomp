/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* PM_Initialize from https://github.com/RonyxDumb/mkds src/arm9/021500a0_PM_Initialize.c (license: none), reused by
 * tools/donor_match.py */
extern unsigned short data_02147ee4;
extern int gPmWork[2];
extern short data_02147f20;
extern char data_02147f0c;
extern int data_02147ef4;
extern void PMi_CommonCallback(void);
extern void PXI_Init(void);
extern int PXI_IsCallbackReady(int bit, int word);
extern void PXI_SetFifoRecvCallback(int a, void *b);
extern void OS_InitMutex(char *p);

/* Library function: initializes power management. */
#pragma opt_strength_reduction off
void PM_Init(void) {
    int i;
    if (data_02147ee4 != 0) {
        return;
    }
    data_02147ee4 = 1;
    gPmWork[0]    = 0;
    gPmWork[1]    = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(8, 1) == 0)
        ;
    PXI_SetFifoRecvCallback(8, (void *) PMi_CommonCallback);
    for (i = 0; i < 4; i++) {
        *(short *) ((char *) &data_02147f20 + (i << 3)) = 0;
    }
    OS_InitMutex(&data_02147f0c);
    data_02147ef4 = *(int *) 0x27ffc3c;
}
