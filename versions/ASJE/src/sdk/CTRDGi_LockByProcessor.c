/* compiler: 1.2/sp2p3 */
/* func_020a74e0 from projets/pokemon-dash/src/donor/func_020a74e0.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned short u16;
typedef long s32;
typedef unsigned long u32;
extern s32 OS_DisableInterrupts(void);
extern u16 OS_ReadOwnerOfLockWord(void *);
extern s32 OS_TryLockCartridge(void *);
extern void OS_RestoreInterrupts(s32);
extern void WaitByLoop(s32);

/* Library function: locks the cartridge bus for this processor. */
void CTRDGi_LockByProcessor(void *arg0, u32 *arg1) {
    for (;;) {
        arg1[1] = OS_DisableInterrupts();
        arg1[0] = OS_ReadOwnerOfLockWord((void *) 0x27FFFE8) & 0x40;
        if (arg1[0] != 0) {
            return;
        }
        if (OS_TryLockCartridge(arg0) == 0) {
            return;
        }
        OS_RestoreInterrupts(arg1[1]);
        WaitByLoop(1);
    }
}
