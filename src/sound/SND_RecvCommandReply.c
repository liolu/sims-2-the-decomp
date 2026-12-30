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
extern u32 data_0214638c;
extern UnkSndCommand *data_02146398;
extern UnkSndCommand *data_02146388;
extern s32 data_0214639c;
extern s32 data_021463a4;
extern UnkSndCommand *data_021463ac[9];

/* Sound library: retrieves a processed command list and returns its commands to the free list. Bit 0 of flags
 * waits for one; returns 0 if none. */
UnkSndCommand *SND_RecvCommandReply(u32 flags) {
    u32 irqState = OS_DisableInterrupts();
    UnkSndCommand *head;
    UnkSndCommand *tail;

    if (flags & 1) {
        while (data_0214638c == SNDi_GetFinishedCommandTag()) {
            OS_RestoreInterrupts(irqState);
            OS_SpinWait(100);
            irqState = OS_DisableInterrupts();
        }
    } else if (data_0214638c == SNDi_GetFinishedCommandTag()) {
        OS_RestoreInterrupts(irqState);
        return 0;
    }

    head = data_021463ac[data_0214639c];
    data_0214639c++;
    if (data_0214639c > 8) {
        data_0214639c = 0;
    }

    tail = head;
    while (tail->next != 0) {
        tail = tail->next;
    }

    if (data_02146398 != 0) {
        data_02146398->next = head;
    } else {
        data_02146388 = head;
    }
    data_02146398 = tail;
    data_021463a4--;
    data_0214638c++;

    OS_RestoreInterrupts(irqState);
    return head;
}
