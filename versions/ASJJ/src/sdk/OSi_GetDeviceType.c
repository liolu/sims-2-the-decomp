/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* Os_GetDebugSystemFlags from https://github.com/RonyxDumb/mkds src/arm9/0200e7b0_Os_GetDebugSystemFlags.c (license: none),
 * reused by tools/donor_match.py */
extern int OS_GetLockID(void);
extern unsigned int OS_DisableInterrupts(void);
extern int OS_ReadOwnerOfLockWord(unsigned short *p);
extern int OS_TryLockCartridge(int x);
extern int OS_UnlockCartridge(int a);
extern void OS_RestoreInterrupts(unsigned int flags);

/* Library function: returns the type of device the program runs on. */
int OSi_GetDeviceType(void) {
    int result;
    int done = 0;
    int x;
    int res;
    unsigned int irq;

    x      = (unsigned short) OS_GetLockID();
    result = done;

    do {
        res = -1;
        irq = OS_DisableInterrupts();
        if ((OS_ReadOwnerOfLockWord((unsigned short *) 0x027fffe8) & 0x40) != 0 || (res = OS_TryLockCartridge(x)) == 0) {
            if (*(unsigned int *) 0x8000000 == 0x544e494e && *(unsigned int *) 0x8000004 == 0x4f444e45) {
                result = 0x1000000;
            } else {
                result = 0x2000000;
            }
            if (res == 0) {
                OS_UnlockCartridge(x);
                done = 1;
            }
        }
        OS_RestoreInterrupts(irq);
    } while (done == 0);

    return result;
}
