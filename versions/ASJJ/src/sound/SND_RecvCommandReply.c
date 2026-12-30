/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */

typedef unsigned int u32;
typedef int s32;
extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);
extern void OS_SpinWait(u32 count);
typedef struct UnkSndCommand {
    struct UnkSndCommand *next;
    s32 id;
    u32 arg[4];
} UnkSndCommand;
extern UnkSndCommand *SND_RecvCommandReply(u32 flags);
extern u32 SNDi_GetFinishedCommandTag(void);
extern u32 data_02145eac;
extern UnkSndCommand *data_02145eb8;
extern UnkSndCommand *data_02145ea8;
extern s32 data_02145ebc;
extern s32 data_02145ec4;
extern UnkSndCommand *data_02145ecc[9];

/* Sound library: retrieves a processed command list and returns its commands to the free list. Bit 0 of flags
 * waits for one; returns 0 if none. */
UnkSndCommand *SND_RecvCommandReply(u32 flags) {
    u32 irqState = OS_DisableInterrupts();
    UnkSndCommand *head;
    UnkSndCommand *tail;

    if (flags & 1) {
        while (data_02145eac == SNDi_GetFinishedCommandTag()) {
            OS_RestoreInterrupts(irqState);
            OS_SpinWait(100);
            irqState = OS_DisableInterrupts();
        }
    } else if (data_02145eac == SNDi_GetFinishedCommandTag()) {
        OS_RestoreInterrupts(irqState);
        return 0;
    }

    head = data_02145ecc[data_02145ebc];
    data_02145ebc++;
    if (data_02145ebc > 8) {
        data_02145ebc = 0;
    }

    tail = head;
    while (tail->next != 0) {
        tail = tail->next;
    }

    if (data_02145eb8 != 0) {
        data_02145eb8->next = head;
    } else {
        data_02145ea8 = head;
    }
    data_02145eb8 = tail;
    data_02145ec4--;
    data_02145eac++;

    OS_RestoreInterrupts(irqState);
    return head;
}
