/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_02061db0 from projets/nintendogs-dachshund/src/donor/func_02061db0.c (same code in another game of this workspace),
 * reused by tools/donor_match.py */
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
extern OSThreadInfo gOsThreadInfo;
extern u32 data_021495d0[9];
extern int data_021495f4[9];
typedef void (*SignalHandler)(int sig);
extern OSMutex data_021496a4;
extern SignalHandler data_021499cc[7];
extern BOOL OS_TryLockMutex(OSMutex *mutex);
extern void OS_LockMutex(OSMutex *mutex);
extern void OS_UnlockMutex(OSMutex *mutex);
extern void exit(int status);

/* MSL C library function: raises the signal sig. */
int raise(int sig) {
    SignalHandler handler;

    if (sig < 1 || sig > 7) {
        return -1;
    }

    if (!OS_TryLockMutex(&data_021496a4)) {
        data_021495d0[7] = gOsThreadInfo.current->id;
        data_021495f4[7] = 1;
    } else if (data_021495d0[7] == gOsThreadInfo.current->id) {
        data_021495f4[7]++;
    } else {
        OS_LockMutex(&data_021496a4);
        data_021495d0[7] = gOsThreadInfo.current->id;
        data_021495f4[7] = 1;
    }

    handler = data_021499cc[sig - 1];
    if (handler != ((SignalHandler) 1)) {
        data_021499cc[sig - 1] = ((SignalHandler) 0);
    }

    if (--data_021495f4[7] == 0) {
        OS_UnlockMutex(&data_021496a4);
    }

    if (handler == ((SignalHandler) 1) || (handler == ((SignalHandler) 0) && sig == 1)) {
        return 0;
    }
    if (handler == ((SignalHandler) 0)) {
        exit(0);
    }
    handler(sig);
    return 0;
}
