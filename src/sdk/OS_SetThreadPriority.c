/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* OS_SetThreadPriority from https://github.com/sturmds/advance-wars-dual-strike-decomp src/sdk/os/os_set_thread_priority.c
 * (license: CC0-1.0), reused by tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef int BOOL;
typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;
typedef struct OSThreadQueue {
    u16 head;
    u16 tail;
} OSThreadQueue;
typedef struct OSMutexQueue {
    OSMutex *head;
    OSMutex *tail;
} OSMutexQueue;
struct OSMutex {
    OSThreadQueue queue;
    OSThread *thread;
    s32 count;
    OSMutex *prev;
    OSMutex *next;
};
typedef void (*ThreadSwapHook)(OSThread *from, OSThread *to);
typedef struct OSThreadInfo {
    u16 isNeedRescheduling;
    u16 maxEntry;
    u16 inIrq;
    u16 pad_6;
    OSThread *current;
    OSThread *list;
    ThreadSwapHook switchCallback;
    OSThread *threads[16];
} OSThreadInfo;
typedef struct OSContext {
    u32 cpsr;
    u32 r[13];
    u32 sp;
    u32 lr;
    u32 pcPlus4;
    u32 spSvc;
    u8 cpContext[0x1c];
} OSContext;
struct OSThread {
    OSContext context;
    u32 state;
    OSThread *next;
    u32 id;
    u32 priority;
    void *profiler;
    OSMutex *mutex;
    OSMutexQueue mutexQueue;
    u32 stackTop;
    u32 stackBottom;
    u32 stackWarningOffset;
    OSThreadQueue joinQueue;
};
extern BOOL OS_SetThreadPriority(OSThread *thread, u32 priority);
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int state);
extern OSThreadInfo gOsThreadInfo;
extern OSThread data_02146048;
extern void OSi_RescheduleThread(void);
extern void OSi_InsertThreadToList(OSThread *thread);

/* Library function: changes the priority of a thread. */
BOOL OS_SetThreadPriority(OSThread *thread, u32 priority) {
    OSThread *cur;
    OSThread *prev;
    int irqState;
    prev     = ((void *) 0);
    cur      = gOsThreadInfo.list;
    irqState = OS_DisableInterrupts();

    while (cur != ((void *) 0) && cur != thread) {
        prev = cur;
        cur  = cur->next;
    }
    if (cur == ((void *) 0) || cur == &data_02146048) {
        OS_RestoreInterrupts(irqState);
        return 0;
    }
    if (cur->priority != priority) {
        if (prev == ((void *) 0)) {
            gOsThreadInfo.list = thread->next;
        } else {
            prev->next = thread->next;
        }
        thread->priority = priority;
        OSi_InsertThreadToList(thread);
        OSi_RescheduleThread();
    }
    OS_RestoreInterrupts(irqState);
    return 1;
}
