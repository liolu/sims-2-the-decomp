/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02039c60 from https://github.com/aricloverEXTRA/PartnersInTimeDECOMP src/nitro/os/os_message.c (license: none), reused
 * by tools/donor_match.py */
typedef unsigned short u16;
typedef unsigned int u32;
typedef u16 OsThreadQueue;
extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);
extern void OS_WakeupThread(OsThreadQueue *queue);
extern void OS_SleepThread(OsThreadQueue *queue);
typedef struct OsMessageQueue {
    OsThreadQueue send_waiters;
    OsThreadQueue receive_waiters;
    void **messages;
    int capacity;
    int first;
    int count;
} OsMessageQueue;
extern int OS_SendMessage(OsMessageQueue *queue, void *message, int flags);

/* Library function: sends a message to a message queue. */
int OS_SendMessage(OsMessageQueue *queue, void *message, int flags) {
    u32 state = OS_DisableInterrupts();
    while (queue->capacity <= queue->count) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(state);
            return 0;
        }
        OS_SleepThread(&queue->send_waiters);
    }
    queue->messages[(queue->first + queue->count) % queue->capacity] = message;
    queue->count++;
    OS_WakeupThread(&queue->receive_waiters);
    OS_RestoreInterrupts(state);
    return 1;
}
