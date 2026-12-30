/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02060484 from https://github.com/tangosdev/sm64ds-decomp src/unnamed/arm9/0206/func_02060484.c (license: MIT), reused
 * by tools/donor_match.py */
typedef unsigned int u32;
extern char gCardCommon[];
extern int gOsThreadInfo[];
extern void OS_SleepThread(void *p);
extern void CARDi_SetTask(void *fn);
extern int CARDi_WriteAndVerifyBackup(void *g);
extern unsigned int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(unsigned int flags);

/* Writes length bytes from source to address address of the backup memory and reads them back to check; a non-zero
 * isAsync makes the operation asynchronous; returns 1 on success. */
int CARD_WriteAndVerifyBackup(int address, int source, int length, int callback, int callbackArg, int isAsync) {
    char *g          = (char *) ((void *) (int) ((char *) (gCardCommon) + (0)));
    unsigned int irq = OS_DisableInterrupts();
    if (*(u32 *) (g + 0x34) & 4) {
        do {
            OS_SleepThread(g + 0xd4);
        } while (*(u32 *) (g + 0x34) & 4);
    }
    *(u32 *) ((void *) (int) ((char *) (g) + (0x34))) |= 4;
    OS_RestoreInterrupts(irq);
    *(int *) (g + 0x18) = source;
    *(int *) (g + 0x1c) = address;
    *(int *) (g + 0x20) = length;
    *(int *) (g + 0x28) = callback;
    *(int *) (g + 0x2c) = callbackArg;
    if (isAsync != 0) {
        CARDi_SetTask((void *) CARDi_WriteAndVerifyBackup);
        return 1;
    }
    *(int *) (gCardCommon + 0xd0) = gOsThreadInfo[2];
    CARDi_WriteAndVerifyBackup(g);
    return (*(int **) g)[0] == 0;
}
