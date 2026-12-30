/* compiler: 1.2/sp2p3  */
/* func_0205b6cc from children-of-mana/src/auto/func_0205b6cc.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned char u8;
typedef long s32;
extern void *OS_DisableInterrupts(void);
extern void OS_SleepThread(void *);
extern void OS_WakeupThread(void *);
extern void OS_RestoreInterrupts(void *);

/* Library function: puts a message at the front of a message queue. */
s32 OS_JamMessage(void *queue, s32 msg, s32 flags) {
    void *temp_r4;
    u8 *b;
    s32 cnt;
    s32 cap;

    b       = (u8 *) queue;
    temp_r4 = OS_DisableInterrupts();
    cnt     = *(s32 *) (b + 8);
    cap     = *(s32 *) (b + 0x10);
    if (cnt <= cap) {
        for (;;) {
            if (!(flags & 1)) {
                OS_RestoreInterrupts(temp_r4);
                return 0;
            }
            OS_SleepThread(queue);
            if (*(s32 *) (b + 8) > *(s32 *) (b + 0x10)) {
                break;
            }
        }
        cnt = *(s32 *) (b + 8);
    }
    *(s32 *) (b + 0xC)                                     = (*(s32 *) (b + 0xC) + cnt - 1) % cnt;
    *(s32 *) (*(u8 **) (b + 4) + (*(s32 *) (b + 0xC) * 4)) = msg;
    *(s32 *) (b + 0x10)                                    = *(s32 *) (b + 0x10) + 1;
    OS_WakeupThread(b + 2);
    OS_RestoreInterrupts(temp_r4);
    return 1;
}
